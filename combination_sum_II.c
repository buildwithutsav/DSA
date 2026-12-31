#include <stdio.h>
#include <stdlib.h>

#define MAX 30

int arr[MAX];
int result[MAX];
int n, target;

int compare(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    return (x > y) - (x < y);
}

void backtrack(int start, int sum, int depth) {

    if (sum == target) {

        printf("[");

        for (int i = 0; i < depth; i++) {
            printf("%d", result[i]);

            if (i < depth - 1) {
                printf(",");
            }
        }

        printf("]\n");
        return;
    }

    for (int i = start; i < n; i++) {

        if (i > start && arr[i] == arr[i - 1]) {
            continue;
        }

        if (arr[i] > target - sum) {
            break;
        }

        result[depth] = arr[i];

        backtrack(i + 1, sum + arr[i], depth + 1);
    }
}

int main() {

    scanf("%d", &n);

    if (n < 0 || n > MAX) {
        printf("Invalid array size\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);

        if (arr[i] <= 0) {
            printf("Elements must be positive\n");
            return 1;
        }
    }

    scanf("%d", &target);

    if (target < 0) {
        printf("Target must be non-negative\n");
        return 1;
    }

    qsort(arr, n, sizeof(int), compare);

    if (target == 0) {
        printf("[]\n");
        return 0;
    }

    backtrack(0, 0, 0);

    return 0;
}