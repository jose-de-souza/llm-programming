/* packet_routing.c — how a packet crosses the internet.
 *
 *   gcc -Wall -Wextra -O2 -o packet_routing packet_routing.c && ./packet_routing
 *   ./packet_routing --trace      # watch the tables converge
 *
 * Nine routers, each knowing ONLY its own cables — nobody has a map.
 * Three acts:
 *
 *  1. CONVERGENCE. Routers gossip with neighbours ("I can reach F at
 *     cost 3") and update tables by the Bellman-Ford rule:
 *         my cost to X = min over neighbours(link to N + N's cost to X)
 *     After a few rounds every table is globally optimal — shortest
 *     paths computed by nodes that never saw the whole network. This
 *     is distance-vector routing (RIP); the other family, link-state
 *     (OSPF), floods the map and runs dijkstra.c locally. Same answers.
 *
 *  2. FORWARDING. A packet goes A -> I carrying only its destination
 *     and a TTL. Each router does ONE lookup in ITS OWN table and
 *     throws the packet at the next hop. (`traceroute` shows the real
 *     thing: each hop that decrements your TTL to 0 reports itself.)
 *
 *  3. FAILURE. The cable in use gets cut; gossip resumes, tables
 *     reconverge, the next packet detours. Nobody is in charge — the
 *     network heals by local rules, which is the design goal
 *     (chapter 8) that let the internet grow without an operator.
 */
#include <stdio.h>
#include <string.h>

#define N 9           /* routers A..I */
#define INF 1000000

static int link_cost[N][N];           /* 0 = no cable          */
static int cost[N][N], hop[N][N];     /* every router's table  */
static int trace;

static void cable(char a, char b, int c) {
    link_cost[a - 'A'][b - 'A'] = link_cost[b - 'A'][a - 'A'] = c;
}

static void build_network(void) {
    memset(link_cost, 0, sizeof link_cost);
    cable('A','B',2); cable('A','C',5); cable('B','C',2); cable('B','D',3);
    cable('C','E',1); cable('D','E',2); cable('D','F',4); cable('E','G',3);
    cable('F','H',2); cable('G','H',2); cable('G','I',6); cable('H','I',2);
}

static int converge(void) {
    for (int r = 0; r < N; r++)               /* reset: self + own cables */
        for (int d = 0; d < N; d++) {
            cost[r][d] = (r == d) ? 0 : link_cost[r][d] ? link_cost[r][d] : INF;
            hop[r][d]  = (r == d) ? r : link_cost[r][d] ? d : -1;
        }
    int rounds = 0, changed = 1;
    while (changed) {
        changed = 0; rounds++;
        for (int r = 0; r < N; r++)                   /* every router      */
            for (int n = 0; n < N; n++) {             /* asks each         */
                if (!link_cost[r][n]) continue;       /* ...neighbour      */
                for (int d = 0; d < N; d++) {         /* about every dest  */
                    int offer = link_cost[r][n] + cost[n][d];
                    if (offer < cost[r][d]) {         /* Bellman-Ford      */
                        cost[r][d] = offer;
                        hop[r][d] = n;
                        changed = 1;
                        if (trace)
                            printf("  round %d: %c learns %c via %c at %d\n",
                                   rounds, 'A' + r, 'A' + d, 'A' + n, offer);
                    }
                }
            }
    }
    return rounds;
}

static void send_packet(int src, int dst) {
    printf("\npacket: %c -> %c, TTL=16\n", 'A' + src, 'A' + dst);
    int at = src, ttl = 16;
    while (at != dst) {
        if (ttl == 0) { puts("  TTL expired — dropped (this stops loops)"); return; }
        if (cost[at][dst] >= INF) {
            printf("  %c: no route to %c — dropped\n", 'A' + at, 'A' + dst);
            return;
        }
        int next = hop[at][dst];
        printf("  %c: my table says '%c: via %c' — forwarding  (TTL=%d)\n",
               'A' + at, 'A' + dst, 'A' + next, ttl);
        at = next; ttl--;
    }
    printf("  %c: that's me. delivered.\n", 'A' + dst);
}

int main(int argc, char **argv) {
    trace = argc > 1 && strcmp(argv[1], "--trace") == 0;

    build_network();
    int rounds = converge();
    printf("=== Act 1: %d routers converged after %d rounds of gossip ===\n", N, rounds);
    printf("        (no router ever saw the whole map)\n");
    printf("\nrouter A's table:  dest  cost  next-hop\n");
    for (int d = 0; d < N; d++)
        printf("                    %c    %4d     %c\n",
               'A' + d, cost[0][d], 'A' + hop[0][d]);

    printf("\n=== Act 2: forwarding — one local lookup per hop ===");
    send_packet(0, 8);                         /* A -> I */

    printf("\n=== Act 3: the H-I cable is cut; the network heals itself ===\n");
    link_cost['H' - 'A']['I' - 'A'] = link_cost['I' - 'A']['H' - 'A'] = 0;
    /* honest note: converge() rebuilds every table from scratch,
     * which sidesteps distance-vector's famous failure mode. Real
     * routers UPDATE stale tables in place, and two neighbours can
     * then lure each other into counting costs up forever —
     * "count to infinity", the reason RIP declares 16 = infinity
     * and this demo's packets carry a TTL. */
    printf("        reconverged after %d rounds\n", converge());
    send_packet(0, 8);

    printf("\nThings to try: cut G-I too (I hangs by one thread); raise\n"
           "A-B to 50 and watch A route around its own cable; --trace\n"
           "shows every Bellman-Ford update that builds the tables.\n");
    return 0;
}
