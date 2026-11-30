#include <stdio.h>
#include <stdlib.h>

#define SIZE 200003

typedef struct Node {
    int key;
    long long count;
    struct Node *next;
} Node;

Node *table[SIZE];

int hashValue(int x) {
    return ((unsigned int)x) % SIZE;
}

long long getCount(int key) {
    int h = hashValue(key);

    Node *p = table[h];

    while (p != NULL) {
        if (p->key == key)
            return p->count;

        p = p->next;
    }

    return 0;
}

void insert(int key) {
    int h = hashValue(key);

    Node *p = table[h];

    while (p != NULL) {
        if (p->key == key) {
            p->count++;
            return;
        }

        p = p->next;
    }

    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    newNode->key = key;
    newNode->count = 1;
    newNode->next = table[h];

    table[h] = newNode;
}

int main() {
    int n, k;
    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid input\n");
        return 0;
    }

    int xr = 0;
    long long answer = 0;

    insert(0);

    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);

        xr ^= x;

        answer += getCount(xr ^ k);

        insert(xr);
    }

    printf("%lld\n", answer);

    for (int i = 0; i < SIZE; i++) {
        Node *p = table[i];

        while (p != NULL) {
            Node *temp = p;
            p = p->next;
            free(temp);
        }
    }

    return 0;
}