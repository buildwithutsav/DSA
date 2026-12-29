
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node *createNode(int value) {
    Node *node = malloc(sizeof(Node));

    if (node == NULL)
        return NULL;

    node->data = value;
    node->left = NULL;
    node->right = NULL;

    return node;
}

int areIdentical(Node *a, Node *b) {
    if (a == NULL && b == NULL)
        return 1;

    if (a == NULL || b == NULL)
        return 0;

    return a->data == b->data &&
           areIdentical(a->left, b->left) &&
           areIdentical(a->right, b->right);
}

void freeTree(Node *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    /*
           Tree 1       Tree 2
              1            1
             / \          / \
            2   3        2   3
    */

    Node *root1 = createNode(1);
    Node *root2 = createNode(1);

    if (root1 == NULL || root2 == NULL)
        goto cleanup;

    root1->left = createNode(2);
    root1->right = createNode(3);

    root2->left = createNode(2);
    root2->right = createNode(3);

    if (root1->left == NULL || root1->right == NULL ||
        root2->left == NULL || root2->right == NULL)
        goto cleanup;

    if (areIdentical(root1, root2))
        printf("Trees are identical\n");
    else
        printf("Trees are not identical\n");

cleanup:
    freeTree(root1);
    freeTree(root2);

    return 0;
}
