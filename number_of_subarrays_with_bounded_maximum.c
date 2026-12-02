#include <stdio.h>

#define MAX 100000

int arr[MAX];

long long countAtMost(int n, int limit) {
    long long count = 0;
    long long length = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i] <= limit) {
            length++;
            count += length;
        } else {
            length = 0;
        }
    }

    return count;
}

int main(void) {
    int n, L, R;

    scanf("%d %d %d", &n, &L, &R);

    if (n <= 0 || n > MAX || L > R) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    long long result =
        countAtMost(n, R) - countAtMost(n, L - 1);

    printf("%lld\n", result);

    return 0;
}