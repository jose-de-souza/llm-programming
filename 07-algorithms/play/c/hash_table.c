/* hash_table.c — O(1) lookup, the structure the modern world runs on.
 *
 *   gcc -Wall -Wextra -O2 -o hash_table hash_table.c && ./hash_table
 *
 * Arrays find by POSITION in O(1); searching by KEY costs O(n) or,
 * sorted, O(log n). The hash table's heresy: COMPUTE the position
 * from the key. A hash function scrambles "lisboa" into a big number;
 * modulo the bucket count, that number IS the index. One scramble,
 * one jump — O(1), unsorted, forever.
 *
 * The price: two keys can scramble to the same bucket (a COLLISION).
 * Fix: each bucket holds a linked list (see linked_list.c) of its
 * entries — "chaining". With a decent hash and enough buckets the
 * chains stay a couple of entries long, and the O(1) survives.
 *
 * This file is, at the appropriate scale, a Python dict, a Java
 * HashMap, a database index, DNS, and the tokenizer lookup in
 * chapter 11. It is the single most load-bearing structure in
 * computing.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N_BUCKETS 8   /* tiny on purpose, so you SEE collisions */

typedef struct Entry {
    char         *key;
    int           value;
    struct Entry *next;         /* the collision chain */
} Entry;

typedef struct {
    Entry *bucket[N_BUCKETS];
} Table;

/* djb2 (Bernstein, 1991): tiny, fast, scrambles well. hash*33 + c. */
static unsigned long hash(const char *s) {
    unsigned long h = 5381;
    for (; *s; s++)
        h = h * 33 + (unsigned char)*s;
    return h;
}

static void set(Table *t, const char *key, int value) {
    unsigned long b = hash(key) % N_BUCKETS;
    for (Entry *e = t->bucket[b]; e; e = e->next)
        if (strcmp(e->key, key) == 0) { e->value = value; return; }
    Entry *e = malloc(sizeof(Entry));       /* new: push onto the chain */
    e->key   = strdup(key);
    e->value = value;
    e->next  = t->bucket[b];
    t->bucket[b] = e;
}

static int *get(Table *t, const char *key) {
    unsigned long b = hash(key) % N_BUCKETS;   /* ONE jump... */
    for (Entry *e = t->bucket[b]; e; e = e->next)
        if (strcmp(e->key, key) == 0)          /* ...short walk */
            return &e->value;
    return NULL;
}

int main(void) {
    Table t = {{0}};
    const char *cities[] = { "lisboa", "porto", "braga", "faro",
                             "evora", "beja", "aveiro", "coimbra",
                             "viseu", "leiria", "setubal", "santarem" };
    for (int i = 0; i < 12; i++)
        set(&t, cities[i], (i + 1) * 11);

    printf("where the hash sent each key (12 keys, %d buckets):\n\n", N_BUCKETS);
    for (int b = 0; b < N_BUCKETS; b++) {
        printf("  bucket %d: ", b);
        for (Entry *e = t.bucket[b]; e; e = e->next)
            printf("%s(%d) ", e->key, e->value);
        printf("\n");
    }

    printf("\nget(\"faro\")  -> %d  (hashed straight to bucket %lu)\n",
           *get(&t, "faro"), hash("faro") % N_BUCKETS);
    printf("get(\"madrid\") -> %s\n", get(&t, "madrid") ? "?" : "not found");
    printf("\nNo sorting, no scanning: the key's own bytes computed the\n"
           "address. Collided keys share a bucket and chain — count the\n"
           "longest chain above; that's your real worst-case lookup.\n"
           "Real tables watch chains grow and double N_BUCKETS (same\n"
           "amortized trick as dynamic_array.c).\n");

    /* chapter 6's rule 3, applied to a whole structure: every chain
     * is a linked list, so freeing the table is linked_list.c's free
     * loop, once per bucket — and both the entry AND its strdup'd
     * key are debts. */
    for (int b = 0; b < N_BUCKETS; b++)
        for (Entry *e = t.bucket[b]; e;) {
            Entry *next = e->next;
            free(e->key);
            free(e);
            e = next;
        }
    return 0;
}
