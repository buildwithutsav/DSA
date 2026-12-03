#include <stdio.h>
#include <stdlib.h>

#define MAXN 1000
#define MAXM 1000

int nums[MAXN];
int multipliers[MAXM];

long long dp[MAXM + 1][MAXM + 1];

long long maxValue(long long a, long long b) {
    return a > b ? a : b;
}

int main(void) {
    int n, m;

    scanf("%d %d", &n, &m);

    if (n <= 0 || n > MAXN ||
        m < 0 || m > MAXM || m > n) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &nums[i]);

    for (int i = 0; i < m; i++)
        scanf("%d", &multipliers[i]);

    const long long NEG_INF = -((long long)1 << 60);

    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= m; j++) {
            dp[i][j] = NEG_INF;
        }
    }

    dp[0][0] = 0;

    for (int i = 0; i < m; i++) {
        for (int left = 0; left <= i; left++) {

            if (dp[i][left] == NEG_INF)
                continue;

            int right = i - left;
            int rightIndex = n - 1 - right;

            long long takeLeft =
                dp[i][left] +
                (long long)nums[left] * multipliers[i];

            long long takeRight =
                dp[i][left] +
                (long long)nums[rightIndex] * multipliers[i];

            dp[i + 1][left + 1] =
                maxValue(dp[i + 1][left + 1], takeLeft);

            dp[i + 1][left] =
                maxValue(dp[i + 1][left], takeRight);
        }
    }

    long long answer = NEG_INF;

    for (int left = 0; left <= m; left++)
        answer = maxValue(answer, dp[m][left]);

    printf("%lld\n", answer);

    return 0;
}