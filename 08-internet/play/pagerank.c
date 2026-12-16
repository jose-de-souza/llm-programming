/* pagerank.c — PageRank on a six-page toy web (Brin & Page, 1998).
 *
 *   gcc -Wall -Wextra -O2 -o pagerank pagerank.c && ./pagerank
 *
 * The idea in one sentence: a page is important if important pages
 * link to it. Imagine a "random surfer" who follows a random link 85%
 * of the time and jumps to a random page 15% of the time; PageRank is
 * the fraction of eternity the surfer spends on each page. Watch the
 * ranking converge in a few iterations of nothing but multiplication
 * and addition (in linear-algebra terms: a matrix times a vector, over
 * and over, until the vector stops moving).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N        6
#define DAMPING  0.85
#define ITER     20

static const char *NAME[N] = { "home", "about", "blog",
                               "post1", "post2", "orphan" };

/* links[i][j] = 1 means page i links to page j */
static const int links[N][N] = {
    /*            home about blog post1 post2 orphan        */
    /* home   */ {  0,   1,   1,   0,    0,    0 },
    /* about  */ {  1,   0,   0,   0,    0,    0 },
    /* blog   */ {  1,   0,   0,   1,    1,    0 },
    /* post1  */ {  0,   0,   1,   0,    1,    0 },
    /* post2  */ {  0,   0,   1,   0,    0,    0 },
    /* orphan */ {  1,   0,   0,   0,    0,    0 },  /* links out; unlinked-to */
};

int main(void) {
    double rank[N], new[N];
    int outdeg[N] = { 0 };

    for (int i = 0; i < N; i++) {
        rank[i] = 1.0 / N;                    /* start: all pages equal */
        for (int j = 0; j < N; j++) outdeg[i] += links[i][j];
    }

    for (int it = 1; it <= ITER; it++) {
        for (int p = 0; p < N; p++) {
            /* votes arriving at p: each linker shares its rank equally */
            double incoming = 0;
            for (int q = 0; q < N; q++)
                if (links[q][p]) incoming += rank[q] / outdeg[q];
            new[p] = (1 - DAMPING) / N + DAMPING * incoming;
        }
        memcpy(rank, new, sizeof rank);

        int top = 0;
        for (int p = 1; p < N; p++) if (rank[p] > rank[top]) top = p;
        double total = 0;                  /* the conservation law:  */
        for (int p = 0; p < N; p++)        /* rank is only ever      */
            total += rank[p];              /* MOVED, never created   */
        printf("iteration %2d: sum=%.3f top=%-6s ", it, total, NAME[top]);
        for (int p = 0; p < N; p++) printf("%s=%.3f ", NAME[p], rank[p]);
        printf("\n");
    }

    printf("\nfinal ranking:\n");
    int order[N];
    for (int i = 0; i < N; i++) order[i] = i;
    for (int i = 0; i < N; i++)               /* tiny selection sort */
        for (int j = i + 1; j < N; j++)
            if (rank[order[j]] > rank[order[i]]) {
                int t = order[i]; order[i] = order[j]; order[j] = t;
            }
    for (int i = 0; i < N; i++) {
        int p = order[i];
        printf("  %-7s %.3f ", NAME[p], rank[p]);
        for (int b = 0; b < (int)(rank[p] * 120); b++) putchar('#');
        printf("\n");
    }

    /* -- the same answer, the slow honest way: actually surf ---------- */
    printf("\nNow forget the algebra and DO it: one surfer, a million\n"
           "random clicks (85%% follow a link, 15%% jump anywhere):\n\n");
    long visits[N] = { 0 };
    const long STEPS = 1000000;
    int here = 0;
    srand(1998);                               /* fixed seed: same walk every run */
    for (long s = 0; s < STEPS; s++) {
        visits[here]++;
        if (outdeg[here] == 0 || rand() % 100 < 15) {
            here = rand() % N;                 /* bored — or stuck on a
                                                  dead end: jump anywhere */
        } else {                               /* follow a random link */
            int k = rand() % outdeg[here];     /* which of my links?   */
            for (int j = 0; j < N; j++)
                if (links[here][j] && k-- == 0) { here = j; break; }
        }
    }
    printf("  page     iterated   counted (%ld clicks)\n", STEPS);
    for (int p = 0; p < N; p++)
        printf("  %-7s  %.3f      %.3f\n",
               NAME[p], rank[p], (double)visits[p] / STEPS);
    printf("\nThe counted column needed no insight at all -- just clicking\n"
           "and tallying -- and it agrees with the algebra to ~3 decimals.\n"
           "PageRank IS the fraction of eternity; the iteration is merely\n"
           "the fast way to compute where eternity settles.\n");

    printf("\nNote the sum column: 1.000 every iteration. Rank is water,\n"
           "poured between pages, never created. If you add a page with\n"
           "NO outgoing links, watch that column: its rank has nowhere\n"
           "to drain, the sum slides below 1, and every number deflates\n"
           "-- the dead-end bug real search engines patch by pretending\n"
           "such a page links to everyone. (The surfer above already\n"
           "wears that patch: stuck on a dead end, it jumps anywhere.)\n");
    printf("\nAdd a page, add links, re-run. Google in 1998 was this idea\n"
           "plus crawling the actual web (chapter 7's crawler.c) — the\n"
           "corpus LLMs now train on.\n");
    return 0;
}
