#include <stdio.h>
#include <stdlib.h>

#define MAX 100000

typedef struct {
    int value;
    int frequency;
} Item;

int compare(const void *a, const void *b) {
    const Item *x = (const Item *)a;
    const Item *y = (const Item *)b;

    if (x->value < y->value) return -1;
    if (x->value > y->value) return 1;
    return 0;
}

int main(void) {
    int n;
    int arr[MAX];

    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    qsort(arr, n, sizeof(int), compare);

    long long operations = 0;

    for (int i = 0; i < n;) {
        int j = i;

        while (j < n && arr[j] == arr[i])
            j++;

        int frequency = j - i;

        if (frequency == 1) {
            printf("-1\n");
            return 0;
        }

        operations += (frequency + 2) / 3;

        i = j;
    }

    printf("%lld\n", operations);

    return 0;
}