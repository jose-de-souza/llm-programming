/* crawler.c — a real web crawler in pure C: sockets, HTTP, BFS.
 *
 *   gcc -Wall -Wextra -O2 -o crawler crawler.c && ./crawler
 *
 * Nothing but libc and the operating system's own system calls
 * (socket, connect, read, write — the same syscall story as
 * chapter 4). The program forks: the child becomes a tiny web
 * server with 30 generated pages; the parent unleashes the crawler
 * on it over genuine HTTP through 127.0.0.1.
 *
 * The crawler is the real thing in miniature — the loop Google's
 * crawler and Common Crawl run at planetary scale:
 *
 *   frontier = pages known but not yet visited      (a QUEUE)
 *   seen     = every URL ever queued                (a HASH TABLE)
 *
 *   take a URL off the frontier, fetch it, extract its links,
 *   queue every link not seen before, repeat until empty.
 *
 * A FIFO frontier makes this breadth-first search: the crawl expands
 * like a ripple — depth 0, then 1, then 2. (Swap the queue for a
 * stack: depth-first search. Same pages found, different order.)
 * It honours robots.txt, the 1994 convention that keeps crawling
 * polite: this site forbids /private/, and the crawler never enters.
 */
#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

#define N_PAGES   30
#define MAX_URLS  128
#define URL_LEN   64
#define BODY_LEN  1024

/* ------------------------------------------------- the little site */

static char site_path[MAX_URLS][URL_LEN];
static char site_body[MAX_URLS][BODY_LEN];
static int  n_site;

static void add_page(const char *path, const char *body) {
    strcpy(site_path[n_site], path);
    strcpy(site_body[n_site], body);
    n_site++;
}

static void build_site(void) {
    add_page("/robots.txt", "User-agent: *\nDisallow: /private/\n");
    srand(7);
    for (int i = 0; i < N_PAGES; i++) {
        char path[URL_LEN], body[BODY_LEN];
        snprintf(path, sizeof path, "/page%d.html", i);
        int len = snprintf(body, sizeof body,
                           "<html><body><h1>Page %d</h1>", i);
        for (int l = 0; l < 3; l++)
            len += snprintf(body + len, sizeof body - len,
                            "<a href=\"/page%d.html\">link</a> ",
                            rand() % N_PAGES);
        if (i == 4)
            len += snprintf(body + len, sizeof body - len,
                            "<a href=\"/private/secret.html\">no</a> ");
        snprintf(body + len, sizeof body - len, "</body></html>");
        add_page(path, body);
    }
    add_page("/private/secret.html", "<html>robots.txt said no.</html>");
    add_page("/orphan1.html", "<html>nobody links to me</html>");
    add_page("/orphan2.html", "<html>me neither</html>");
}

/* ------------------------------------- the server (child process) */

static void serve_forever(int listener) {
    char buf[2048];
    for (;;) {
        int conn = accept(listener, NULL, NULL);
        if (conn < 0) continue;
        long got = read(conn, buf, sizeof buf - 1);
        if (got > 0) {
            buf[got] = 0;
            char path[URL_LEN] = "/";
            sscanf(buf, "GET %63s", path);              /* parse request */
            const char *body = NULL;
            for (int i = 0; i < n_site; i++)
                if (strcmp(site_path[i], path) == 0) body = site_body[i];
            char resp[BODY_LEN + 128];
            int n = snprintf(resp, sizeof resp,
                             "HTTP/1.0 %s\r\nContent-Type: text/html\r\n\r\n%s",
                             body ? "200 OK" : "404 Not Found",
                             body ? body : "gone");
            if (write(conn, resp, n) < 0) { /* client went away: fine */ }
        }
        close(conn);
    }
}

/* ------------------------------------- the client side: fetch(url) */

static int server_port;

static long fetch(const char *path, char *out, long cap) {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) return -1;
    struct sockaddr_in addr = { 0 };
    addr.sin_family = AF_INET;
    addr.sin_port   = htons(server_port);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);
    if (connect(s, (struct sockaddr *)&addr, sizeof addr) < 0) {
        close(s);   /* chapter 6's debt rule applies to fds too */
        return -1;
    }

    char req[256];
    int n = snprintf(req, sizeof req, "GET %s HTTP/1.0\r\n\r\n", path);
    if (write(s, req, n) < 0) { close(s); return -1; }

    long total = 0, got;
    while ((got = read(s, out + total, cap - 1 - total)) > 0)
        total += got;
    close(s);
    out[total] = 0;
    char *body = strstr(out, "\r\n\r\n");     /* skip the headers */
    if (!body) return -1;
    memmove(out, body + 4, total - (body + 4 - out) + 1);
    return total;
}

/* ------------------------- 'seen': a hash set (see c/hash_table.c) */

#define N_BUCKETS 64
static struct Seen { char url[URL_LEN]; struct Seen *next; } *bucket[N_BUCKETS];

static unsigned long hash(const char *s) {
    unsigned long h = 5381;
    for (; *s; s++) h = h * 33 + (unsigned char)*s;
    return h;
}

static int seen_contains(const char *url) {
    for (struct Seen *e = bucket[hash(url) % N_BUCKETS]; e; e = e->next)
        if (strcmp(e->url, url) == 0) return 1;
    return 0;
}

/* returns 1 if url was new (and remembers it), 0 if already seen */
static int first_sighting(const char *url) {
    unsigned long b = hash(url) % N_BUCKETS;
    for (struct Seen *e = bucket[b]; e; e = e->next)
        if (strcmp(e->url, url) == 0) return 0;
    struct Seen *e = malloc(sizeof *e);
    strcpy(e->url, url);
    e->next = bucket[b];
    bucket[b] = e;
    return 1;
}

/* -------------------------------------------------- the crawler */

static char disallow[4][URL_LEN];
static int  n_disallow;

static void read_robots(void) {
    char page[8192];
    if (fetch("/robots.txt", page, sizeof page) < 0) return;
    for (char *line = strtok(page, "\n"); line; line = strtok(NULL, "\n"))
        if (strncmp(line, "Disallow:", 9) == 0 && n_disallow < 4) {
            char *p = line + 9;
            while (*p == ' ') p++;
            strcpy(disallow[n_disallow++], p);
        }
    printf("robots.txt disallows: %s\n\n", n_disallow ? disallow[0] : "(nothing)");
}

int main(void) {
    build_site();

    /* a listening socket on a port the OS picks, then fork the server */
    int listener = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = { 0 };
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    bind(listener, (struct sockaddr *)&addr, sizeof addr);
    socklen_t len = sizeof addr;
    getsockname(listener, (struct sockaddr *)&addr, &len);
    server_port = ntohs(addr.sin_port);
    listen(listener, 8);

    pid_t child = fork();
    if (child == 0) { serve_forever(listener); return 0; }
    close(listener);
    printf("child %d is serving %d pages at http://127.0.0.1:%d\n\n",
           child, n_site, server_port);

    read_robots();

    /* BFS. The frontier is a ring of (url, depth); seen is the hash set. */
    static char frontier[MAX_URLS][URL_LEN];
    static int  depth[MAX_URLS];
    int head = 0, tail = 0, crawled = 0, skipped = 0;

    strcpy(frontier[tail], "/page0.html");
    depth[tail++] = 0;
    first_sighting("/page0.html");

    char page[8192];
    while (head < tail) {                         /* queue not empty */
        char *url = frontier[head];
        int d = depth[head++];
        if (fetch(url, page, sizeof page) < 0) continue;
        crawled++;

        int links = 0;
        char found[8][URL_LEN];
        for (char *p = page; (p = strstr(p, "href=\"")); links++) {
            p += 6;
            char *q = strchr(p, '"');
            if (!q || q - p >= URL_LEN || links >= 8) break;
            memcpy(found[links], p, q - p);
            found[links][q - p] = 0;
        }
        printf("%*s[depth %d] %-16s (%d links)\n", 2 * d, "", d, url, links);

        for (int i = 0; i < links; i++) {
            int forbidden = 0;
            for (int j = 0; j < n_disallow; j++)
                if (strncmp(found[i], disallow[j], strlen(disallow[j])) == 0)
                    forbidden = 1;
            if (forbidden) { skipped++; continue; }
            if (first_sighting(found[i]) && tail < MAX_URLS) {
                strcpy(frontier[tail], found[i]);
                depth[tail++] = d + 1;
            }
        }
    }

    printf("\ncrawled %d of %d pages; respected robots.txt %d time%s\n",
           crawled, n_site - 1, skipped, skipped == 1 ? "" : "s");
    printf("never found:");
    for (int i = 0; i < n_site; i++)
        if (strstr(site_path[i], ".html") && !strstr(site_path[i], "private")
            && !seen_contains(site_path[i]))
            printf(" %s", site_path[i]);
    printf("\n— the orphans, plus any page no chain of links reaches.\n");
    printf("A crawler finds only what something links to; that bias is in\n");
    printf("your search results AND in LLM training data (chapter 11).\n");
    printf("\nThe crawl's output (page -> links) is exactly PageRank's\n");
    printf("input: chapter 8's pagerank.c starts where this file stops.\n");

    kill(child, SIGTERM);
    waitpid(child, NULL, 0);
    return 0;
}
