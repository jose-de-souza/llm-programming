/* memory.c — the stack, the heap, and the discipline of owning memory.
 *
 *   gcc -Wall -Wextra -O2 -o memory memory.c && ./memory
 *
 * C gives you two kinds of memory and makes YOU the janitor of one:
 *
 *   THE STACK — local variables. Created when a function is entered,
 *   destroyed the instant it returns. Fast, automatic, small
 *   (megabytes), and each nested call stacks a new "frame" on top.
 *
 *   THE HEAP — malloc(). Yours from malloc to free, across any number
 *   of function calls. Big (gigabytes), flexible — and NOTHING frees
 *   it but you. Every malloc is a debt; free is the repayment.
 *
 * The three classic sins of heap ownership, each shown below as a
 * pattern (and each the cause of real-world crashes and CVEs):
 *   1. the LEAK           — malloc, lose the pointer, never free
 *   2. USE-AFTER-FREE     — keep using memory you returned
 *   3. the DOUBLE FREE    — repay the same debt twice
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- two globals, planted here so act 5 can point at their districts */
static int g_initialized = 42; /* data segment: globals WITH a value   */
static int g_zeroed;           /* BSS segment: globals that start at 0 */

/* --- the stack grows: each call gets a fresh frame ----------------
 * (noinline stops the optimizer from flattening the calls into one
 * frame, which would hide exactly what we want to see)              */
static __attribute__((noinline)) void descend(int depth, char *where_parent) {
    char here[32];                     /* lives in THIS call's frame   */
    /* subtracting pointers into two different frames is itself UB in
     * strict C, so we compare them as plain integers (intptr_t)      */
    printf("  depth %d: my frame is at %p  (%+ld bytes from caller's)\n",
           depth, (void *)here,
           (long)((intptr_t)here - (intptr_t)where_parent));
    if (depth < 3)
        descend(depth + 1, here);
    here[0] = 0;   /* touch the frame after the call: keeps it real   */
}   /* <- on return, this frame ceases to exist. Any pointer to it
     *    is now a lie — that's why returning &local is a classic bug. */

int main(void) {
    printf("=== Act 1: watch the stack stack ===\n");
    char base;
    descend(1, &base);
    printf("  each frame sits below the last: that's the call stack,\n"
           "  the same one your debugger shows as a 'stack trace'.\n\n");

    printf("=== Act 2: stack vs heap — two different neighbourhoods ===\n");
    int  on_stack = 1;
    int *on_heap  = malloc(sizeof *on_heap);
    *on_heap = 2;
    printf("  &on_stack = %p   (stack: high addresses, auto-managed)\n",
           (void *)&on_stack);
    printf("  on_heap   = %p   (heap: a different region entirely)\n",
           (void *)on_heap);
    printf("  The gap between them is most of your address space.\n\n");

    printf("=== Act 3: the ownership discipline, as a checklist ===\n");
    char *msg = malloc(32);                   /* 1. borrow             */
    snprintf(msg, 32, "every malloc...");     /* 2. use, within bounds */
    printf("  %s\n", msg);
    free(msg);                                /* 3. repay              */
    msg = NULL;                               /* 4. drop the claim     */
    /* Step 4 is the cheap vaccine: freeing NULL is defined to do
     * nothing, and dereferencing NULL crashes INSTANTLY and loudly —
     * infinitely better than the alternatives below.               */
    printf("  ...needs its free, then NULL the pointer.\n\n");

    printf("=== Act 4: the three sins — patterns only; running them ===\n"
           "    is what C punishes with undefined behavior\n\n");
    printf("  SIN 1, the leak:\n"
           "      p = malloc(100); p = malloc(200);   // first 100 bytes:\n"
           "      unreachable forever. A server doing this per request\n"
           "      dies by a thousand cuts. (Tool: valgrind sees them all.)\n\n");
    printf("  SIN 2, use-after-free:\n"
           "      free(p); printf(\"%%s\", p);           // p still holds the\n"
           "      old address, the bytes may even LOOK intact — until the\n"
           "      allocator hands that block to someone else and two parts\n"
           "      of your program silently share memory. The nastiest bug\n"
           "      class in C, because it works in the demo and fails at 3am.\n\n");
    printf("  SIN 3, double free:\n"
           "      free(p); free(p);                   // corrupts the\n"
           "      allocator's own bookkeeping. Modern glibc aborts with\n"
           "      'double free or corruption' — a mercy, not a bug.\n\n");

    printf("=== Act 5: the whole map — one street, six districts ===\n");
    printf("  Every address this chapter has printed lives on ONE map.\n"
           "  Here it is, from low addresses to high, from THIS run:\n\n");
    printf("  %p  TEXT    the code itself (main lives here)\n",
           (void *)main);
    printf("  %p  RODATA  string literals (read-only: writing = crash)\n",
           (const void *)"i am a literal");
    printf("  %p  DATA    globals with initial values (g_initialized)\n",
           (void *)&g_initialized);
    printf("  %p  BSS     globals that start as zero (g_zeroed)\n",
           (void *)&g_zeroed);
    printf("  %p  HEAP    malloc land — grows UPWARD as you borrow\n",
           (void *)on_heap);
    printf("  %p  STACK   locals and frames — grows DOWNWARD per call\n",
           (void *)&on_stack);
    printf("\n  Heap and stack grow TOWARD each other across a huge gap;\n"
           "  'stack overflow' is the stack hitting its limit. Run this\n"
           "  program twice: every number changes (that's ASLR, from the\n"
           "  history section, scrambling the street per run) — but the\n"
           "  ORDER of the districts never does.\n\n");
    free(on_heap);           /* act 2's borrow, repaid — valgrind-clean */
    on_heap = NULL;

    printf("The deal C offers: nothing happens behind your back — no\n"
           "garbage collector pauses, no hidden costs, malloc and free\n"
           "do exactly what they say, when you say. In exchange, the\n"
           "bookkeeping is YOURS. Python (chapters 10-11) takes the\n"
           "opposite deal — and Python's own garbage collector is\n"
           "written in... this.\n");
    return 0;
}
