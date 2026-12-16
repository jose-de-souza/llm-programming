/* linked_list.c — the structure LISP is made of (chapter 5).
 *
 *   gcc -Wall -Wextra -O2 -o linked_list linked_list.c && ./linked_list
 *
 * The array's opposite. Elements live WHEREVER malloc put them, and
 * each node carries the address of the next — the list's shape is
 * stored in the data itself. The trades, versus an array:
 *
 *     reach element #i          array O(1)    list O(n)  (walk & count)
 *     insert/delete mid-stream  array O(n)    list O(1)  (two pointers)
 *     CPU cache friendliness    excellent     terrible   (scattered)
 *
 * That last line is modern reality: on today's hardware the array
 * often wins even where the list is "theoretically" better, because
 * chasing pointers all over RAM stalls the CPU. Know both, measure.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int          value;
    struct Node *next;   /* the address of the next node, or NULL */
} Node;

static Node *push_front(Node *head, int value) {
    Node *n = malloc(sizeof(Node));
    n->value = value;
    n->next  = head;     /* new node points at the old chain */
    return n;            /* and becomes the new head          */
}

/* The list's superpower: given a node, splice after it in O(1) —
 * no shifting of neighbours, just two pointer writes. */
static void insert_after(Node *at, int value) {
    Node *n = malloc(sizeof(Node));
    n->value = value;
    n->next  = at->next;
    at->next = n;
}

static void delete_after(Node *at) {
    Node *victim = at->next;
    if (victim) {
        at->next = victim->next;  /* route the chain around it */
        free(victim);
    }
}

static void print_list(const char *label, const Node *head) {
    printf("%-28s", label);
    for (const Node *n = head; n; n = n->next)
        printf("%d -> ", n->value);
    printf("NULL\n");
}

int main(void) {
    Node *head = NULL;
    for (int i = 5; i >= 1; i--)
        head = push_front(head, i * 10);
    print_list("built:", head);

    /* note each node's scattered address — this IS the structure */
    for (Node *n = head; n; n = n->next)
        printf("  value %2d lives at %p\n", n->value, (void *)n);

    insert_after(head->next, 25);           /* after the 2nd node: O(1) */
    print_list("insert 25 after 20:", head);

    delete_after(head->next);               /* and gone again: O(1)     */
    print_list("delete it again:", head);

    while (head) { Node *n = head->next; free(head); head = n; }
    return 0;
}
