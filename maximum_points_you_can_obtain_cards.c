#include <stdio.h>

#define MAX 100000

int main(void) {
    int n, k;
    int cards[MAX];

    scanf("%d %d", &n, &k);

    if (n <= 0 || n > MAX || k < 0 || k > n) {
        printf("Invalid input\n");
        return 0;
    }

    long long total = 0;

    for (int i = 0; i < n; i++) {
        scanf("%d", &cards[i]);
        total += cards[i];
    }

    if (k == n) {
        printf("%lld\n", total);
        return 0;
    }

    int windowSize = n - k;
    long long windowSum = 0;

    for (int i = 0; i < windowSize; i++)
        windowSum += cards[i];

    long long minWindow = windowSum;

    for (int i = windowSize; i < n; i++) {
        windowSum += cards[i];
        windowSum -= cards[i - windowSize];

        if (windowSum < minWindow)
            minWindow = windowSum;
    }

    printf("%lld\n", total - minWindow);

    return 0;
}