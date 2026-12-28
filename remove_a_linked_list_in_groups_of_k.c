
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *createNode(int value) {
    Node *node = malloc(sizeof(Node));

    if (node == NULL)
        return NULL;

    node->data = value;
    node->next = NULL;

    return node;
}

Node *reverseKGroup(Node *head, int k) {
    if (head == NULL || k <= 1)
        return head;

    Node dummy;
    dummy.next = head;

    Node *groupPrev = &dummy;

    while (1) {
        Node *kth = groupPrev;

        for (int i = 0; i < k && kth != NULL; i++)
            kth = kth->next;

        if (kth == NULL)
            break;

        Node *groupNext = kth->next;

        Node *prev = groupNext;
        Node *current = groupPrev->next;

        while (current != groupNext) {
            Node *nextNode = current->next;
            current->next = prev;
            prev = current;
            current = nextNode;
        }

        Node *oldGroupStart = groupPrev->next;

        groupPrev->next = kth;
        groupPrev = oldGroupStart;
    }

    return dummy.next;
}

void freeList(Node *head) {
    while (head != NULL) {
        Node *temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    int n, k;

    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid list size\n");
        return 1;
    }

    Node *head = NULL;
    Node *tail = NULL;

    for (int i = 0; i < n; i++) {
        int value;
        scanf("%d", &value);

        Node *node = createNode(value);

        if (node == NULL) {
            printf("Memory allocation failed\n");
            freeList(head);
            return 1;
        }

        if (head == NULL)
            head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
    }

    scanf("%d", &k);

    if (k <= 0) {
        printf("Group size must be positive\n");
        freeList(head);
        return 1;
    }

    head = reverseKGroup(head, k);

    printf("Updated list: ");

    Node *current = head;

    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");

    freeList(head);

    return 0;
}
