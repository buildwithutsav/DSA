#include <stdio.h>

int main() {
    int n;
    scanf("%d", &n);

    if (n <= 0) {
        printf("-1\n");
        return 0;
    }

    int arr[n];

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);

        if (arr[i] < 0) {
            printf("Invalid input\n");
            return 0;
        }
    }

    if (n == 1) {
        printf("0\n");
        return 0;
    }

    int jumps = 0;
    int currentEnd = 0;
    int farthest = 0;

    for (int i = 0; i < n - 1; i++) {

        if (i > farthest) {
            printf("-1\n");
            return 0;
        }

        long long reach = (long long)i + arr[i];

        if (reach > n - 1)
            reach = n - 1;

        if (reach > farthest)
            farthest = (int)reach;

        if (i == currentEnd) {

            if (farthest == currentEnd) {
                printf("-1\n");
                return 0;
            }

            jumps++;
            currentEnd = farthest;

            if (currentEnd >= n - 1)
                break;
        }
    }

    printf("%d\n", jumps);

    return 0;
}