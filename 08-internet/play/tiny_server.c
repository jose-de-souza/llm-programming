/* tiny_server.c — a web server in one C file: the web is simpler than it looks.
 *
 *   gcc -Wall -Wextra -O2 -o tiny_server tiny_server.c && ./tiny_server
 *   ./tiny_server 9090        # pick another port
 *
 * HTTP (Berners-Lee, 1989-91) is just text over a socket. Below is the
 * entire stack a 1990 web server needed, as bare system calls:
 *
 *   socket()  make a phone line        bind()    claim a number
 *   listen()  start answering          accept()  pick up one call
 *   read()    hear "GET /path ..."     write()   recite the page
 *
 * Run it, point a browser at the printed address, and watch every raw
 * request appear in the terminal — the protocol, visible. Then try:
 *
 *   curl -v http://localhost:8000/hello
 */
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <sys/socket.h>
#include <unistd.h>

static const char *PAGE =
    "<!doctype html>\n"
    "<title>tiny server</title>\n"
    "<h1>Hello from %s</h1>\n"
    "<p>This page travelled to you as plain text over a TCP socket,\n"
    "exactly as Berners-Lee designed it in 1990 — served this time by\n"
    "~100 lines of C talking straight to the operating system.</p>\n"
    "<p>Try another path: <a href=\"/anything/you/like\">/anything/you/like</a></p>\n";

int main(int argc, char **argv) {
    /* a browser that disconnects mid-reply would otherwise kill us
     * with SIGPIPE; ignoring it turns that into a write() error */
    signal(SIGPIPE, SIG_IGN);

    int port = argc > 1 ? atoi(argv[1]) : 8000;

    int listener = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1;                      /* reuse the port after a restart */
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);

    struct sockaddr_in addr = { 0 };
    addr.sin_family      = AF_INET;
    addr.sin_port        = htons(port);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(listener, (struct sockaddr *)&addr, sizeof addr) < 0) {
        perror("bind");
        return 1;
    }
    listen(listener, 8);
    printf("serving on http://localhost:%d  (Ctrl+C to stop)\n\n", port);

    for (;;) {
        int conn = accept(listener, NULL, NULL);
        if (conn < 0) continue;

        char req[2048] = { 0 };
        long got = read(conn, req, sizeof req - 1);
        if (got > 0) {
            /* show the raw request, up to the first blank line */
            char *end = strstr(req, "\r\n\r\n");
            if (end) *end = 0;
            printf("---- raw request ----\n%s\n---------------------\n", req);

            char path[256] = "/";
            sscanf(req, "GET %255s", path);

            char body[2048], resp[4096];
            int rlen;
            if (strcmp(path, "/secret") == 0) {
                /* one reserved path, so curl -v can show you the
                 * OTHER famous status line */
                rlen = snprintf(resp, sizeof resp,
                                "HTTP/1.0 404 Not Found\r\n"
                                "Content-Type: text/plain\r\n"
                                "Content-Length: 22\r\n"
                                "\r\n"
                                "nothing here. honest.\n");
            } else {
                int blen = snprintf(body, sizeof body, PAGE, path);
                rlen = snprintf(resp, sizeof resp,
                                "HTTP/1.0 200 OK\r\n"
                                "Content-Type: text/html; charset=utf-8\r\n"
                                "Content-Length: %d\r\n"
                                "\r\n"              /* blank line: headers done */
                                "%s", blen, body);
            }
            if (write(conn, resp, rlen) < 0) perror("write");
        }
        close(conn);   /* HTTP/1.0: one request, one connection */
    }
}
