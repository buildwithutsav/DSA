
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct {
    Node *node;
    unsigned long long position;
} QueueItem;

Node *createNode(int value) {
    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL)
        return NULL;

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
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

    if (n <= 0 || n > 100000) {
        printf("Invalid input\n");
        return 0;
    }

    int *values = malloc((size_t)n * sizeof(int));
    Node **nodes = calloc((size_t)n, sizeof(Node *));

    if (values == NULL || nodes == NULL) {
        printf("Memory allocation failed\n");
        free(values);
        free(nodes);
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &values[i]);

    if (values[0] == -1) {
        printf("0\n");
        free(values);
        free(nodes);
        return 0;
    }

    nodes[0] = createNode(values[0]);

    if (nodes[0] == NULL) {
        printf("Memory allocation failed\n");
        free(values);
        free(nodes);
        return 1;
    }

    int parent = 0;
    int child = 1;

    while (parent < n && child < n) {
        if (nodes[parent] != NULL) {
            if (child < n && values[child] != -1) {
                nodes[child] = createNode(values[child]);

                if (nodes[child] == NULL)
                    goto memory_error;

                nodes[parent]->left = nodes[child];
            }
            child++;

            if (child < n && values[child] != -1) {
                nodes[child] = createNode(values[child]);

                if (nodes[child] == NULL)
                    goto memory_error;

                nodes[parent]->right = nodes[child];
            }
            child++;
        }

        parent++;
    }

    {
        QueueItem *queue = malloc(
            (size_t)n * sizeof(QueueItem)
        );

        if (queue == NULL)
            goto memory_error;

        int front = 0, rear = 0;
        unsigned long long maxWidth = 0;

        queue[rear++] = (QueueItem){nodes[0], 0};

        while (front < rear) {
            int levelSize = rear - front;

            unsigned long long first =
                queue[front].position;

            unsigned long long last = first;

            for (int i = 0; i < levelSize; i++) {
                QueueItem current = queue[front++];

                unsigned long long pos =
                    current.position - first;

                last = pos;

                if (current.node->left != NULL) {
                    queue[rear++] = (QueueItem){
                        current.node->left,
                        2 * pos
                    };
                }

                if (current.node->right != NULL) {
                    queue[rear++] = (QueueItem){
                        current.node->right,
                        2 * pos + 1
                    };
                }
            }

            unsigned long long width = last + 1;

            if (width > maxWidth)
                maxWidth = width;
        }

        printf("%llu\n", maxWidth);
        free(queue);
    }

    freeTree(nodes[0]);
    free(values);
    free(nodes);

    return 0;

memory_error:
    printf("Memory allocation failed\n");

    freeTree(nodes[0]);
    free(values);
    free(nodes);

    return 1;
}
