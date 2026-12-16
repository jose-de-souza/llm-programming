/* binary_tree.c — binary search, frozen into a shape.
 *
 *   gcc -Wall -Wextra -O2 -o binary_tree binary_tree.c && ./binary_tree
 *
 * A binary search tree is what you get if binary search's "go left or
 * right of the middle" stops being a calculation and becomes the
 * structure itself: every node holds a value, everything smaller
 * hangs to its left, everything bigger to its right. Then:
 *
 *   search: one comparison per LEVEL, ~log2(n) levels   -> O(log n)
 *   insert: search for where it should be; put it there -> O(log n)
 *   read everything in sorted order: left, self, right  -> O(n)
 *
 * That last one ("in-order traversal") is the party trick below:
 * numbers inserted in shuffled order come back out sorted — sorting
 * as a side effect of the shape. The fine print: insert ALREADY
 * sorted input and every node hangs right — the "tree" degenerates
 * into a linked list and O(log n) dies. Real libraries use
 * self-balancing variants (red-black trees, B-trees: every SQL index)
 * that rotate nodes to stay bushy. Same idea, plus discipline.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int          value;
    struct Node *left, *right;
} Node;

static Node *insert(Node *root, int value) {
    if (!root) {                       /* found the empty spot: claim it */
        Node *n = malloc(sizeof(Node));
        n->value = value;
        n->left = n->right = NULL;
        return n;
    }
    if (value < root->value)
        root->left = insert(root->left, value);
    else if (value > root->value)
        root->right = insert(root->right, value);
    return root;                       /* duplicates: ignored */
}

static int search(const Node *root, int value, int *steps) {
    if (!root) return 0;
    (*steps)++;
    if (value == root->value) return 1;
    return search(value < root->value ? root->left : root->right,
                  value, steps);
}

static void in_order(const Node *root) {
    if (!root) return;
    in_order(root->left);              /* everything smaller first,   */
    printf("%d ", root->value);        /* then me,                    */
    in_order(root->right);             /* then everything bigger.     */
}

static int height(const Node *root) {
    if (!root) return 0;
    int l = height(root->left), r = height(root->right);
    return 1 + (l > r ? l : r);
}

static void free_tree(Node *root) {
    if (!root) return;
    free_tree(root->left); free_tree(root->right); free(root);
}

int main(void) {
    int shuffled[15] = { 50, 30, 70, 20, 80, 10, 60, 40,
                         90, 25, 75, 35, 65, 15, 85 };
    Node *tree = NULL;
    for (int i = 0; i < 15; i++)
        tree = insert(tree, shuffled[i]);

    printf("inserted shuffled: ");
    for (int i = 0; i < 15; i++) printf("%d ", shuffled[i]);
    printf("\nin-order traversal: ");
    in_order(tree);
    printf("   <- sorted, for free\n\n");

    int steps = 0;
    search(tree, 65, &steps);
    printf("search(65): found in %d comparisons (15 values, height %d)\n",
           steps, height(tree));

    /* the degenerate case: sorted input */
    Node *stick = NULL;
    for (int i = 1; i <= 15; i++)
        stick = insert(stick, i);
    steps = 0;
    search(stick, 15, &steps);
    printf("same 15 values inserted IN ORDER: height %d, search(15) "
           "takes %d comparisons\n", height(stick), steps);
    printf("— the tree collapsed into a list. Balance is everything\n"
           "(and keeping it automatically is what red-black/B-trees do).\n");

    free_tree(tree); free_tree(stick);
    return 0;
}
