/* big_o_race.c — feel big-O with a stopwatch and a step counter.
 *
 *   gcc -Wall -Wextra -O2 -o big_o_race big_o_race.c && ./big_o_race
 *
 * Two races, pure C:
 *
 *   1. SEARCH: find a number in a sorted array — linear scan vs
 *      binary search.
 *   2. SORT:   bubble sort vs quicksort, counting comparisons.
 *
 * Both contestants in each race are correct, and both are a few
 * lines. The only difference is HOW THE STEP COUNT GROWS WITH n —
 * and watch what that alone does to the clock.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ------------------------------------------------------------ search */

static long linear_search(const int *a, long n, int target) {
    long steps = 0;
    for (long i = 0; i < n; i++) {
        steps++;
        if (a[i] == target) break;
    }
    return steps;
}

static long binary_search(const int *a, long n, int target) {
    long steps = 0, lo = 0, hi = n - 1;
    while (lo <= hi) {
        steps++;
        long mid = lo + (hi - lo) / 2;
        if (a[mid] == target) break;
        if (a[mid] < target) lo = mid + 1; else hi = mid - 1;
    }
    return steps;
}

static void search_race(void) {
    printf("RACE 1 — search a sorted array for its last element (worst case)\n");
    printf("%12s %14s %14s\n", "n", "linear steps", "binary steps");
    for (long n = 1000; n <= 10000000; n *= 10) {
        int *a = malloc(n * sizeof(int));
        for (long i = 0; i < n; i++) a[i] = (int)i;
        printf("%12ld %14ld %14ld\n", n,
               linear_search(a, n, (int)(n - 1)),
               binary_search(a, n, (int)(n - 1)));
        free(a);
    }
    printf("\nEach 10x of n multiplies the scan's work by 10 and adds ~3\n"
           "steps to binary search. A phone book of all 8 billion humans:\n"
           "scan 8,000,000,000 looks — binary search 33.\n\n");
}

/* -------------------------------------------------------------- sort */

static long long cmps;   /* comparison counter shared by both sorts */

static void bubble_sort(int *a, long n) {
    for (long end = n - 1; end > 0; end--)
        for (long i = 0; i < end; i++) {
            cmps++;
            if (a[i] > a[i + 1]) {
                int t = a[i]; a[i] = a[i + 1]; a[i + 1] = t;
            }
        }
}

/* Hoare 1961: pick a pivot, partition around it, recurse on halves. */
static void quicksort(int *a, long lo, long hi) {
    if (lo >= hi) return;
    int pivot = a[lo + (hi - lo) / 2];
    long i = lo, j = hi;
    while (i <= j) {
        while (cmps++, a[i] < pivot) i++;
        while (cmps++, a[j] > pivot) j--;
        if (i <= j) {
            int t = a[i]; a[i] = a[j]; a[j] = t;
            i++; j--;
        }
    }
    quicksort(a, lo, j);
    quicksort(a, i, hi);
}

static double seconds(clock_t a, clock_t b) {
    return (double)(b - a) / CLOCKS_PER_SEC;
}

static void sort_race(void) {
    printf("RACE 2 — sort a shuffled array\n");
    printf("%8s %15s %13s %12s %12s\n",
           "n", "bubble cmps", "quick cmps", "bubble time", "quick time");
    double secs_per_cmp = 0;
    srand(42);
    for (long n = 2000; n <= 16000; n *= 2) {
        int *a = malloc(n * sizeof(int));
        int *b = malloc(n * sizeof(int));
        for (long i = 0; i < n; i++) a[i] = b[i] = rand();

        cmps = 0; clock_t t0 = clock();
        bubble_sort(a, n);
        long long bc = cmps; clock_t t1 = clock();
        cmps = 0;
        quicksort(b, 0, n - 1);
        long long qc = cmps; clock_t t2 = clock();

        printf("%8ld %15lld %13lld %11.3fs %11.3fs\n",
               n, bc, qc, seconds(t0, t1), seconds(t1, t2));
        secs_per_cmp = seconds(t0, t1) / (double)bc;
        free(a); free(b);
    }
    double n = 100000000.0;   /* a hundred million items */
    double est = secs_per_cmp * n * n / 2.0;
    double est_q = secs_per_cmp * n * 26.6;  /* log2(1e8) = 26.6 */
    printf("\nDoubling n ~4x-es bubble's work, ~2x-es quicksort's.\n");
    printf("Extrapolation, from the SAME measured cost per comparison:\n"
           "bubble-sorting 100 million items on this machine = %.0f\n"
           "YEARS; quicksort = %.0f seconds. Same machine, same rate —\n"
           "only the exponent differs.\n",
           est / 3600 / 24 / 365, est_q);
    printf("That difference is the subject of this chapter.\n");
}

int main(void) {
    search_race();
    sort_race();
    return 0;
}
