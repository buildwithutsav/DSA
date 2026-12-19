
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    long long key;
    int index;
    int used;
} Entry;

uint64_t hashValue(long long key) {
    uint64_t x = (uint64_t)key;

    x ^= x >> 30;
    x *= UINT64_C(0xbf58476d1ce4e5b9);
    x ^= x >> 27;
    x *= UINT64_C(0x94d049bb133111eb);
    x ^= x >> 31;

    return x;
}

int findIndex(Entry table[], size_t capacity,
              long long key) {
    size_t pos = (size_t)hashValue(key) & (capacity - 1);

    while (table[pos].used) {
        if (table[pos].key == key)
            return table[pos].index;

        pos = (pos + 1) & (capacity - 1);
    }

    return -1;
}

void insertFirst(Entry table[], size_t capacity,
                 long long key, int index) {
    size_t pos = (size_t)hashValue(key) & (capacity - 1);

    while (table[pos].used) {
        if (table[pos].key == key)
            return;

        pos = (pos + 1) & (capacity - 1);
    }

    table[pos].used = 1;
    table[pos].key = key;
    table[pos].index = index;
}

int main(void) {
    int n;
    long long k;

    scanf("%d", &n);

    if (n <= 0 || n > 1000000) {
        printf("Invalid input\n");
        return 0;
    }

    int *a = malloc((size_t)n * sizeof(int));

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    scanf("%lld", &k);

    size_t capacity = 1;

    while (capacity < 2 * (size_t)n + 2)
        capacity *= 2;

    Entry *table = calloc(capacity, sizeof(Entry));

    if (table == NULL) {
        printf("Memory allocation failed\n");
        free(a);
        return 1;
    }

    insertFirst(table, capacity, 0, -1);

    long long prefix = 0;
    int maxLength = 0;

    for (int i = 0; i < n; i++) {
        prefix += a[i];

        int previous = findIndex(
            table, capacity, prefix - k
        );

        if (previous != -1) {
            int length = i - previous;

            if (length > maxLength)
                maxLength = length;
        }

        insertFirst(table, capacity, prefix, i);
    }

    printf("%d\n", maxLength);

    free(a);
    free(table);

    return 0;
}
