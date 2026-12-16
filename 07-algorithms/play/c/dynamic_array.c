/* dynamic_array.c — the structure behind Python's list and C++'s vector.
 *
 *   gcc -Wall -Wextra -O2 -o dynamic_array dynamic_array.c && ./dynamic_array
 *
 * An array is the fastest structure there is: element i lives at
 * address (start + i*size), one multiplication away — O(1), and the
 * elements sit side by side in memory, which the CPU's cache loves.
 * Its weakness: the size is fixed at malloc time.
 *
 * The fix is the GROWTH TRICK: when full, allocate a new array TWICE
 * the size and copy everything over. Copying is O(n), but it happens
 * so rarely (only at sizes 1, 2, 4, 8, ...) that spread over all the
 * pushes it averages out to O(1) per push — "amortized constant time".
 * Watch the cap column below: the copies get rarer as fast as they
 * get bigger. That one trick is why you may append to a Python list
 * a billion times without thinking about memory at all.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int    *data; /* pointer to the first element, on the heap */
    size_t  len;  /* how many elements are in use              */
    size_t  cap;  /* how many fit before we must grow          */
} Array;

static Array array_new(void) {
    Array a = { malloc(sizeof(int)), 0, 1 };
    return a;
}

static void array_push(Array *a, int value) {
    if (a->len == a->cap) {                     /* full: double and copy */
        /* never p = realloc(p, ...): if realloc fails it returns NULL
         * and the only pointer to the old block is gone — leak AND
         * crash. Catch the result in a fresh name first. */
        int *grown = realloc(a->data, 2 * a->cap * sizeof(int));
        if (!grown) { perror("realloc"); exit(1); }
        a->data = grown;
        a->cap *= 2;
        printf("        [grew to capacity %zu — copied %zu elements]\n",
               a->cap, a->len);
    }
    a->data[a->len++] = value;
}

static int array_get(const Array *a, size_t i) {
    return a->data[i];                          /* start + i*4: one step */
}

int main(void) {
    Array a = array_new();
    for (int i = 1; i <= 17; i++) {
        printf("push %2d\n", i * 10);
        array_push(&a, i * 10);
    }
    printf("\nlen=%zu cap=%zu; a[12]=%d, fetched in O(1)\n",
           a.len, a.cap, array_get(&a, 12));
    printf("17 pushes caused copies at sizes 1,2,4,8,16 = %d element moves\n",
           1 + 2 + 4 + 8 + 16);
    printf("— about 2 moves per push, FOREVER, however big it gets.\n");
    free(a.data);
    return 0;
}
