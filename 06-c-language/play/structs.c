/*
 * structs.c — boxes glued together, and functions you can point at.
 *
 * Two features turn C from a calculator into a language you can
 * build *anything* with:
 *
 *   structs           — glue a few variables into one new shape
 *   function pointers — treat code itself as a value you can store,
 *                       pass around, and call later
 *
 * Every data structure in chapter 7 (linked list, hash table, tree)
 * is structs chained by pointers; every callback ever written — the
 * comparator you hand to qsort, the handler a server calls when a
 * request arrives — is a function pointer. Watch both in slow motion.
 *
 *   gcc -Wall -Wextra -O2 -o structs structs.c && ./structs
 */

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h> /* offsetof */
#include <string.h>

/* ------------------------------------------------------------------ */
/* Act 1 cast: a struct is adjacent mailboxes under one roof           */
/* ------------------------------------------------------------------ */

struct point {
    int x; /* 4 boxes            */
    int y; /* the next 4 boxes   */
};

/* ------------------------------------------------------------------ */
/* Act 3 cast: by value vs by pointer                                  */
/* ------------------------------------------------------------------ */

static void move_copy(struct point p) /* receives a PHOTOCOPY */
{
    p.x += 100; /* changes the copy; the original never hears of it */
}

static void move_real(struct point *p) /* receives the ADDRESS */
{
    p->x += 100; /* walks to the real struct and changes it */
}

/* ------------------------------------------------------------------ */
/* Act 4 cast: four tiny functions with the same shape                 */
/* ------------------------------------------------------------------ */

static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
static int mul(int a, int b) { return a * b; }
static int rem(int a, int b) { return b ? a % b : 0; }

/* Act 5 cast: a comparator, the function pointer everyone meets first */

static int by_value(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y); /* negative, zero, positive */
}

int main(void)
{
    /* -------------------------------------------------------------- */
    printf("=== Act 1: a struct is boxes glued together ===\n\n");

    struct point p = { 10, 20 };

    printf("  struct point has x (an int) and y (an int)\n");
    printf("  sizeof(struct point) = %zu bytes\n", sizeof(struct point));
    printf("  p lives at      %p\n", (void *)&p);
    printf("  p.x lives at    %p   (offset %zu)\n",
           (void *)&p.x, offsetof(struct point, x));
    printf("  p.y lives at    %p   (offset %zu)\n",
           (void *)&p.y, offsetof(struct point, y));
    printf("\n  Same street, adjacent houses: the compiler just\n");
    printf("  remembers 'x is 0 boxes in, y is 4 boxes in'.\n");
    printf("  A struct is not a new kind of memory — it is a LABELED\n");
    printf("  STRETCH of the same mailboxes you already know.\n\n");

    /* -------------------------------------------------------------- */
    printf("=== Act 2: -> is just * and . holding hands ===\n\n");

    struct point *q = &p;

    printf("  q = &p, so q holds %p\n", (void *)q);
    printf("  (*q).y = %d   (walk to the struct, take its y)\n", (*q).y);
    printf("  q->y   = %d   (same thing, nicer costume)\n", q->y);
    printf("\n  '->' exists because (*q).y was so common and so ugly\n");
    printf("  that the language grew an abbreviation. When you read\n");
    printf("  node->next in chapter 7, hear: 'follow the pointer,\n");
    printf("  then take the next field'.\n\n");

    /* -------------------------------------------------------------- */
    printf("=== Act 3: structs obey the photocopy rule too ===\n\n");

    printf("  before:            p.x = %d\n", p.x);
    move_copy(p);
    printf("  after move_copy:   p.x = %d   (function got a photocopy)\n",
           p.x);
    move_real(&p);
    printf("  after move_real:   p.x = %d   (function got the address)\n",
           p.x);
    printf("\n  Same lesson as swap(&a, &b) in pointers.c — and the\n");
    printf("  reason real programs pass structs by pointer: copying a\n");
    printf("  two-int struct is cheap, copying a 10,000-byte one is not.\n\n");

    /* -------------------------------------------------------------- */
    printf("=== Act 4: a function has an address too ===\n\n");

    printf("  code lives in memory (chapter 4!), so functions have\n");
    printf("  house numbers like everything else:\n\n");
    printf("  add is at %p\n", (void *)add);
    printf("  mul is at %p\n", (void *)mul);

    int (*op)(int, int); /* op: pointer to 'function taking two
                            ints, returning int' */

    op = add;
    printf("\n  op = add;  op(7, 5) = %d\n", op(7, 5));
    op = mul;
    printf("  op = mul;  op(7, 5) = %d\n", op(7, 5));

    printf("\n  ONE call site, DIFFERENT behavior, decided at runtime\n");
    printf("  by which address sits in op. Store them in an array and\n");
    printf("  you get a dispatch table — a tiny interpreter:\n\n");

    struct {
        char sym;
        int (*fn)(int, int);
    } table[] = {
        { '+', add }, { '-', sub }, { '*', mul }, { '%', rem },
    };

    for (size_t i = 0; i < sizeof table / sizeof table[0]; i++)
        printf("    7 %c 5 = %d\n", table[i].sym, table[i].fn(7, 5));

    printf("\n  Chapter 4's toy CPU dispatched opcodes with if/elif;\n");
    printf("  this table IS that idea, one level down. And when\n");
    printf("  chapter 10 swaps one activation function for another,\n");
    printf("  it is doing exactly this.\n\n");

    /* -------------------------------------------------------------- */
    printf("=== Act 5: qsort — handing your code to a library ===\n\n");

    int nums[] = { 42, 7, 19, 3, 88, 1 };
    size_t n = sizeof nums / sizeof nums[0];

    qsort(nums, n, sizeof nums[0], by_value);

    printf("  qsort knows HOW to sort but not WHAT 'smaller' means\n");
    printf("  for your data — so you pass it a comparator function:\n\n");
    printf("  sorted:");
    for (size_t i = 0; i < n; i++)
        printf(" %d", nums[i]);
    printf("\n\n  This is the oldest callback in computing, and the\n");
    printf("  pattern behind every event handler you will ever write:\n");
    printf("  'here is my function — call it when you need me.'\n");

    return 0;
}
