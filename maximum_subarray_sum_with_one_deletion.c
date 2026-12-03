#include <stdio.h>

#define MAX 100000

int arr[MAX];

long long maxValue(long long a, long long b) {
    return a > b ? a : b;
}

int main(void) {
    int n;

    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    long long noDelete = arr[0];
    long long oneDelete = -1LL << 60;
    long long answer = arr[0];

    for (int i = 1; i < n; i++) {
        long long newOneDelete =
            maxValue(noDelete, oneDelete + arr[i]);

        long long newNoDelete =
            maxValue(arr[i], noDelete + arr[i]);

        noDelete = newNoDelete;
        oneDelete = newOneDelete;

        answer = maxValue(answer, noDelete);
        answer = maxValue(answer, oneDelete);
    }

    printf("%lld\n", answer);

    return 0;
}