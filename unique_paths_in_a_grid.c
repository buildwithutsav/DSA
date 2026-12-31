#include <stdio.h>
#include <limits.h>

#define MAX 100

int main() {
    int m, n;

    scanf("%d %d", &m, &n);

    if (m <= 0 || m > MAX || n <= 0 || n > MAX) {
        printf("Invalid grid dimensions\n");
        return 1;
    }

    unsigned long long dp[n];

    for (int j = 0; j < n; j++)
        dp[j] = 1;

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            if (ULLONG_MAX - dp[j] < dp[j - 1]) {
                printf("Path count exceeds supported range\n");
                return 1;
            }

            dp[j] += dp[j - 1];
        }
    }

    printf("Unique paths: %llu\n", dp[n - 1]);

    return 0;
}
