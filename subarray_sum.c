
#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 262147

typedef struct {
    long long key;
    long long count;
    int used;
} Entry;

Entry table[TABLE_SIZE];

unsigned long long hash(long long key) {
    unsigned long long x = (unsigned long long)key;
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;
    return x % TABLE_SIZE;
}

int findSlot(long long key) {
    int index = (int)hash(key);

    while (table[index].used && table[index].key != key) {
        index = (index + 1) % TABLE_SIZE;
    }

    return index;
}

int main() {
    int n;
    long long k;

    scanf("%d", &n);

    long long a[n];

    for (int i = 0; i < n; i++)
        scanf("%lld", &a[i]);

    scanf("%lld", &k);

    int slot = findSlot(0);
    table[slot].used = 1;
    table[slot].key = 0;
    table[slot].count = 1;

    long long prefix = 0;
    long long answer = 0;

    for (int i = 0; i < n; i++) {
        prefix += a[i];

        // Avoid overflow in prefix - k.
        if (!((k > 0 && prefix < LLONG_MIN + k) ||
              (k < 0 && prefix > LLONG_MAX + k))) {
            slot = findSlot(prefix - k);

            if (table[slot].used)
                answer += table[slot].count;
        }

        slot = findSlot(prefix);

        if (!table[slot].used) {
            table[slot].used = 1;
            table[slot].key = prefix;
            table[slot].count = 0;
        }

        table[slot].count++;
    }

    printf("Number of subarrays: %lld\n", answer);

    return 0;
}
