
#include <stdio.h>
#include <stdlib.h>

#define MAX 100000

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

int inorder[MAX];
int postorder[MAX];
int postIndex;

Node *createNode(int value) {
    Node *node = malloc(sizeof(Node));

    if (node == NULL)
        return NULL;

    node->data = value;
    node->left = NULL;
    node->right = NULL;

    return node;
}

Node *buildTree(int inStart, int inEnd) {
    if (inStart > inEnd)
        return NULL;

    int rootValue = postorder[postIndex--];

    int rootIndex = inStart;

    while (rootIndex <= inEnd &&
           inorder[rootIndex] != rootValue) {
        rootIndex++;
    }

    if (rootIndex > inEnd)
        return NULL;

    Node *root = createNode(rootValue);

    if (root == NULL)
        return NULL;

    root->right = buildTree(rootIndex + 1, inEnd);
    root->left = buildTree(inStart, rootIndex - 1);

    return root;
}

void preorder(Node *root) {
    if (root == NULL)
        return;

    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void freeTree(Node *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void) {
    int n;
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &inorder[i]);

    for (int i = 0; i < n; i++)
        scanf("%d", &postorder[i]);

    postIndex = n - 1;

    Node *root = buildTree(0, n - 1);

    if (root == NULL || postIndex != -1) {
        printf("Invalid traversals or memory allocation failure\n");
        freeTree(root);
        return 1;
    }

    preorder(root);
    printf("\n");

    freeTree(root);

    return 0;
}
