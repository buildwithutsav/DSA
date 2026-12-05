#include <stdio.h>
#include <stdlib.h>

#define MAX 100000

typedef struct {
    long long value;
    long long cost;
} Item;

Item items[MAX];

int compare(const void *a, const void *b) {
    const Item *x = (const Item *)a;
    const Item *y = (const Item *)b;

    if (x->value < y->value) return -1;
    if (x->value > y->value) return 1;
    return 0;
}

int main(void) {
    int n;
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid input\n");
        return 0;
    }

    long long totalCost = 0;

    for (int i = 0; i < n; i++) {
        scanf("%lld", &items[i].value);
    }

    for (int i = 0; i < n; i++) {
        scanf("%lld", &items[i].cost);

        if (items[i].cost < 0) {
            printf("Invalid input\n");
            return 0;
        }

        totalCost += items[i].cost;
    }

    if (totalCost == 0) {
        printf("0\n");
        return 0;
    }

    qsort(items, n, sizeof(Item), compare);

    long long cumulative = 0;
    long long target = items[0].value;

    for (int i = 0; i < n; i++) {
        cumulative += items[i].cost;

        if (cumulative >= totalCost / 2 +
                          totalCost % 2) {
            target = items[i].value;
            break;
        }
    }

    long long answer = 0;

    for (int i = 0; i < n; i++) {
        long long difference = items[i].value - target;

        if (difference < 0)
            difference = -difference;

        answer += difference * items[i].cost;
    }

    printf("%lld\n", answer);

    return 0;
}