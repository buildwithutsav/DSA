
#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 200003

typedef struct {
    int key;
    int used;
} Entry;

Entry table[TABLE_SIZE];

unsigned int hash(int key) {
    unsigned int x = (unsigned int)key;
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    return x % TABLE_SIZE;
}

int contains(int key) {
    unsigned int index = hash(key);

    while (table[index].used) {
        if (table[index].key == key)
            return 1;

        index = (index + 1) % TABLE_SIZE;
    }

    return 0;
}

int insert(int key) {
    unsigned int index = hash(key);

    while (table[index].used) {
        if (table[index].key == key)
            return 1;

        index = (index + 1) % TABLE_SIZE;
    }

    table[index].used = 1;
    table[index].key = key;

    return 1;
}

int main() {
    int n;
    scanf("%d", &n);

    if (n < 0 || n > 100000) {
        printf("Invalid array size\n");
        return 1;
    }

    int a[n];

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        insert(a[i]);
    }

    int longest = 0;

    for (int i = 0; i < n; i++) {
        if (a[i] == -2147483648)
            continue;

        if (!contains(a[i] - 1)) {
            int current = a[i];
            int length = 1;

            while (current != 2147483647 &&
                   contains(current + 1)) {
                current++;
                length++;
            }

            if (length > longest)
                longest = length;
        }
    }

    printf("Longest consecutive sequence: %d\n", longest);

    return 0;
}
