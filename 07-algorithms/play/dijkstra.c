/* dijkstra.c — shortest paths, the algorithm inside every GPS.
 *
 *   gcc -Wall -Wextra -O2 -o dijkstra dijkstra.c && ./dijkstra
 *   ./dijkstra Faro Braga        # one route, end to end
 *   ./dijkstra --trace           # watch the frontier settle
 *
 * A dozen Portuguese cities, road distances in km, and the exact
 * algorithm from the 3-page 1959 paper: grow a set of SETTLED
 * cities — cities whose shortest distance is final — by always
 * absorbing the nearest unsettled one. Nothing can ever undercut
 * that city later (any other route would pass through something
 * even farther), so greedy is provably optimal here.
 *
 * With only 12 cities we find "nearest unsettled" by a plain scan,
 * O(n) each round -> O(n²) total. Real routers and GPS units keep
 * the frontier in a HEAP (a tree with the minimum always on top),
 * which drops it to O(n log n). Structure chosen = exponent changed:
 * this chapter's two halves meet in that one sentence.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 12
#define INF 1000000

static const char *CITY[N] = {
    "Lisboa", "Setubal", "Evora", "Beja", "Faro", "Santarem",
    "Leiria", "Coimbra", "Aveiro", "Viseu", "Porto", "Braga"
};

/* roads[i][j] = km between city i and j, 0 = no direct road */
static int roads[N][N];

static void road(const char *a, const char *b, int km);
static int id(const char *name);

static void build_map(void) {
    road("Lisboa", "Setubal", 50);   road("Lisboa", "Evora", 130);
    road("Lisboa", "Leiria", 130);   road("Lisboa", "Santarem", 80);
    road("Setubal", "Evora", 100);   road("Setubal", "Beja", 140);
    road("Evora", "Beja", 80);       road("Evora", "Santarem", 120);
    road("Beja", "Faro", 150);       road("Santarem", "Leiria", 70);
    road("Leiria", "Coimbra", 70);   road("Coimbra", "Aveiro", 60);
    road("Coimbra", "Viseu", 90);    road("Aveiro", "Porto", 70);
    road("Viseu", "Porto", 130);     road("Viseu", "Braga", 170);
    road("Porto", "Braga", 50);
}

static int id(const char *name) {
    for (int i = 0; i < N; i++)
        if (strcmp(CITY[i], name) == 0) return i;
    return -1;
}

static void road(const char *a, const char *b, int km) {
    roads[id(a)][id(b)] = roads[id(b)][id(a)] = km;
}

static void dijkstra(int start, int dist[N], int prev[N], int trace) {
    int settled[N] = {0};
    for (int i = 0; i < N; i++) { dist[i] = INF; prev[i] = -1; }
    dist[start] = 0;

    for (int round = 0; round < N; round++) {
        /* find the nearest city not yet settled */
        int u = -1;
        for (int i = 0; i < N; i++)
            if (!settled[i] && (u < 0 || dist[i] < dist[u])) u = i;
        if (dist[u] == INF) break;            /* the rest are unreachable */
        settled[u] = 1;
        if (trace)
            printf("  settle %-9s at %4d km  (%d/%d)\n",
                   CITY[u], dist[u], round + 1, N);
        /* relax: does going through u improve any neighbour? */
        for (int v = 0; v < N; v++)
            if (roads[u][v] && dist[u] + roads[u][v] < dist[v]) {
                dist[v] = dist[u] + roads[u][v];
                prev[v] = u;
            }
    }
}

static void print_path(const int prev[N], int v) {
    if (prev[v] >= 0) { print_path(prev, prev[v]); printf(" -> "); }
    printf("%s", CITY[v]);
}

int main(int argc, char **argv) {
    build_map();
    int trace = 0, start = id("Lisboa"), goal = -1;
    const char *args[2]; int na = 0;
    for (int i = 1; i < argc; i++)
        if (strcmp(argv[i], "--trace") == 0) trace = 1;
        else if (na < 2) args[na++] = argv[i];
    if (na > 0 && (start = id(args[0])) < 0) { puts("unknown city"); return 1; }
    if (na > 1 && (goal = id(args[1])) < 0)  { puts("unknown city"); return 1; }

    int dist[N], prev[N];
    printf("Shortest roads from %s:\n", CITY[start]);
    dijkstra(start, dist, prev, trace);

    if (goal >= 0) {
        printf("\n%s -> %s: %d km via ", CITY[start], CITY[goal], dist[goal]);
        print_path(prev, goal);
        printf("\n");
    } else {
        printf("\n");
        for (int i = 0; i < N; i++) {
            if (i == start) continue;
            printf("  %-9s %4d km   ", CITY[i], dist[i]);
            print_path(prev, i);
            printf("\n");
        }
    }
    printf("\nThings to try: add road(\"Lisboa\",\"Coimbra\",200) and see what\n"
           "reroutes; delete Porto's roads and watch Braga's detour; --trace\n"
           "shows the settling order — nearest first, never revisited.\n");
    return 0;
}
