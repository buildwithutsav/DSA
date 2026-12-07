#include <stdio.h>

#define MAX 100000

long long nums[MAX];
long long windowSum[MAX];
int leftBest[MAX];
int rightBest[MAX];

int main(void) {
    int n, k;

    scanf("%d %d", &n, &k);

    if (n < 3 || n > MAX || k <= 0 || 3LL * k > n) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        scanf("%lld", &nums[i]);

    int count = n - k + 1;

    long long sum = 0;

    for (int i = 0; i < k; i++)
        sum += nums[i];

    windowSum[0] = sum;

    for (int i = 1; i < count; i++) {
        sum += nums[i + k - 1];
        sum -= nums[i - 1];
        windowSum[i] = sum;
    }

    int best = 0;

    for (int i = 0; i < count; i++) {
        if (windowSum[i] > windowSum[best])
            best = i;

        leftBest[i] = best;
    }

    best = count - 1;

    for (int i = count - 1; i >= 0; i--) {
        if (windowSum[i] >= windowSum[best])
            best = i;

        rightBest[i] = best;
    }

    long long maxTotal = -1LL << 60;
    int answer1 = -1, answer2 = -1, answer3 = -1;

    for (int mid = k; mid < count - k; mid++) {
        int first = leftBest[mid - k];
        int third = rightBest[mid + k];

        long long total =
            windowSum[first] +
            windowSum[mid] +
            windowSum[third];

        if (total > maxTotal) {
            maxTotal = total;
            answer1 = first;
            answer2 = mid;
            answer3 = third;
        }
    }

    printf("%d %d %d\n", answer1, answer2, answer3);

    return 0;
}
