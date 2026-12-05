#include <stdio.h>
#include <stdlib.h>

#define MAX 100000

typedef struct {
    long long boxes;
    long long units;
} Box;

Box arr[MAX];

int compare(const void *a, const void *b) {
    const Box *x = (const Box *)a;
    const Box *y = (const Box *)b;

    if (x->units > y->units) return -1;
    if (x->units < y->units) return 1;
    return 0;
}

int main(void) {
    int n;
    long long truckSize;

    scanf("%d %lld", &n, &truckSize);

    if (n <= 0 || n > MAX || truckSize < 0) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        scanf("%lld %lld", &arr[i].boxes,
                          &arr[i].units);

        if (arr[i].boxes < 0 || arr[i].units < 0) {
            printf("Invalid input\n");
            return 0;
        }
    }

    qsort(arr, n, sizeof(Box), compare);

    long long answer = 0;

    for (int i = 0; i < n && truckSize > 0; i++) {
        long long take = arr[i].boxes;

        if (take > truckSize)
            take = truckSize;

        answer += take * arr[i].units;
        truckSize -= take;
    }

    printf("%lld\n", answer);

    return 0;
}