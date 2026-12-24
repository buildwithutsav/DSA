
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

int main() {
    int n;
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

        Node *newNode = createNode(value);

        if (newNode == NULL) {
            printf("Memory allocation failed\n");

            while (head != NULL) {
                Node *temp = head;
                head = head->next;
                free(temp);
            }

            return 1;
        }

        if (head == NULL)
            head = tail = newNode;
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    Node *current = head;

    while (current != NULL && current->next != NULL) {
        if (current->data == current->next->data) {
            Node *duplicate = current->next;
            current->next = duplicate->next;
            free(duplicate);
        } else {
            current = current->next;
        }
    }

    printf("Updated list: ");

    current = head;

    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");

    while (head != NULL) {
        Node *temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
