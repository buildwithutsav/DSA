#include <stdio.h>

#define MAX 100000

long long arr[MAX];
long long windowSum[MAX];
long long bestLeft[MAX];

int main(void) {
    int n, k;

    scanf("%d %d", &n, &k);

    if (n <= 0 || n > MAX || k <= 0 || 2LL * k > n) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        scanf("%lld", &arr[i]);

    int count = n - k + 1;

    long long sum = 0;

    for (int i = 0; i < k; i++)
        sum += arr[i];

    windowSum[0] = sum;

    for (int i = 1; i < count; i++) {
        sum += arr[i + k - 1];
        sum -= arr[i - 1];

        windowSum[i] = sum;
    }

    bestLeft[0] = windowSum[0];

    for (int i = 1; i < count; i++) {
        bestLeft[i] = bestLeft[i - 1];

        if (windowSum[i] > bestLeft[i])
            bestLeft[i] = windowSum[i];
    }

    long long answer = 0;

    for (int second = k; second < count; second++) {
        long long total =
            bestLeft[second - k] + windowSum[second];

        if (total > answer)
            answer = total;
    }

    printf("%lld\n", answer);

    return 0;
}