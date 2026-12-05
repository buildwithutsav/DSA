#include <stdio.h>

#define MAX 100000

long long arr[MAX];

int main(void) {
    int n;

    scanf("%d", &n);

    if (n < 2 || n > MAX) {
        printf("Invalid input\n");
        return 0;
    }

    long long total = 0;

    for (int i = 0; i < n; i++) {
        scanf("%lld", &arr[i]);
        total += arr[i];
    }

    long long leftSum = 0;
    int answer = 0;

    for (int i = 0; i < n - 1; i++) {
        leftSum += arr[i];

        long long rightSum = total - leftSum;

        if (leftSum >= rightSum)
            answer++;
    }

    printf("%d\n", answer);

    return 0;
}