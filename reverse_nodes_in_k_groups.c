
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *createNode(int value) {
    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL)
        return NULL;

    newNode->data = value;
    newNode->next = NULL;

    return newNode;
}

Node *reverseKGroup(Node *head, int k) {
    Node dummy;
    dummy.next = head;

    Node *groupPrev = &dummy;

    while (1) {
        Node *kth = groupPrev;

        // Find the kth node
        for (int i = 0; i < k && kth != NULL; i++)
            kth = kth->next;

        if (kth == NULL)
            break;

        Node *groupNext = kth->next;

        Node *prev = groupNext;
        Node *current = groupPrev->next;

        // Reverse the current group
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

int main(void) {
    int n, k;

    scanf("%d", &n);

    if (n < 0 || n > 100000) {
        printf("Invalid input\n");
        return 0;
    }

    Node *head = NULL;
    Node *tail = NULL;

    for (int i = 0; i < n; i++) {
        int value;
        scanf("%d", &value);

        Node *newNode = createNode(value);

        if (newNode == NULL) {
            printf("Memory allocation failed\n");
            freeList(head);
            return 1;
        }

        if (head == NULL)
            head = tail = newNode;
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    scanf("%d", &k);

    if (k <= 0) {
        printf("Invalid k\n");
        freeList(head);
        return 0;
    }

    head = reverseKGroup(head, k);

    Node *current = head;

    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");

    freeList(head);

    return 0;
}
