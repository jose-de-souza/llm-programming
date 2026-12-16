/* pointers.c — the idea that makes C *C*: addresses are just values.
 *
 *   gcc -Wall -Wextra -O2 -o pointers pointers.c && ./pointers
 *
 * Chapter 4 showed memory as one long street of numbered cells. A
 * pointer is nothing more than one of those numbers, stored in a
 * variable, with two operators around it:
 *
 *     &x   "the address of x"       (which house is x in?)
 *     *p   "the thing at address p" (knock on that door)
 *
 * Everything below — arrays, strings, pointer arithmetic, functions
 * that modify their arguments — is those two operators, applied.
 */
#include <stdio.h>

/* C passes arguments BY VALUE: a function gets copies. To let it
 * modify the caller's variables, you hand it their ADDRESSES. (This
 * is why scanf needs the &: it must write into your variable.)   */
static void swap(int *a, int *b) {
    int tmp = *a;      /* read the int that a points at  */
    *a = *b;
    *b = tmp;
}

int main(void) {
    /* --- act 1: a pointer is a number you can print ------------- */
    int x = 42;
    int *p = &x;                      /* p now holds x's address    */

    printf("=== Act 1: the two operators ===\n");
    printf("  x  = %d, and it lives at address %p\n", x, (void *)&x);
    printf("  p  = %p   (the same number, stored in a variable)\n", (void *)p);
    printf("  *p = %d   (knock on that door: there's x)\n", *p);
    *p = 99;                          /* write through the pointer  */
    printf("  after '*p = 99', x is %d — one cell, two names\n\n", x);

    /* --- act 2: pointer arithmetic knows the size of things ------ */
    int  nums[4]  = { 10, 20, 30, 40 };
    char text[4]  = { 'a', 'b', 'c', 'd' };
    int  *ip = nums;
    char *cp = text;

    printf("=== Act 2: arithmetic in units of 'one of what I point at' ===\n");
    printf("  ip   = %p   cp   = %p\n", (void *)ip, (void *)cp);
    printf("  ip+1 = %p   cp+1 = %p\n", (void *)(ip + 1), (void *)(cp + 1));
    printf("  +1 moved ip by %zu bytes (an int) but cp by %zu byte (a char).\n",
           sizeof(int), sizeof(char));
    printf("  The compiler scales every step by sizeof(*pointer).\n\n");

    /* --- act 3: a[i] IS *(a + i) --------------------------------- */
    printf("=== Act 3: the array secret ===\n");
    printf("  nums[2]    = %d\n", nums[2]);
    printf("  *(nums+2)  = %d   (identical: a[i] is defined as *(a+i))\n",
           *(nums + 2));
    printf("  2[nums]    = %d   (legal! addition commutes, so this is\n"
           "                     *(2+nums). Never write it. Know why it works.)\n\n",
           2[nums]);

    /* --- act 4: walking an array by pointer ---------------------- */
    printf("=== Act 4: the idiomatic walk ===\n  ");
    for (int *q = nums; q < nums + 4; q++)   /* classic C: march a pointer */
        printf("%d ", *q);
    printf("\n  (no index variable at all: the pointer IS the position)\n\n");

    /* --- act 5: strings are pointers to their first letter ------- */
    const char *s = "hello";
    printf("=== Act 5: a string is a char pointer ===\n");
    printf("  s     = \"%s\", starting at %p\n", s, (const void *)s);
    printf("  s+1   = \"%s\"  (point one letter later: a new 'string')\n", s + 1);
    printf("  *s    = '%c'   (dereference: just the first char)\n\n", *s);

    /* --- act 6: why functions take pointers ---------------------- */
    int a = 1, b = 2;
    swap(&a, &b);
    printf("=== Act 6: why functions take pointers ===\n");
    printf("  swap(&a, &b): a=%d b=%d\n", a, b);
    printf("  swap received the ADDRESSES, so it could reach back into\n"
           "  main's variables. Without the &, it would have swapped\n"
           "  private copies and main would never know.\n");
    return 0;
}
