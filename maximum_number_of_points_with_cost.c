
#include <stdio.h>
#include <stdlib.h>

#define NEG_INF (-(1LL << 60))

int main(void) {
    int n, m;
    scanf("%d %d", &n, &m);

    if (n <= 0 || m <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    long long *dp = malloc((size_t)m * sizeof(long long));
    long long *left = malloc((size_t)m * sizeof(long long));
    long long *right = malloc((size_t)m * sizeof(long long));

    if (dp == NULL || left == NULL || right == NULL) {
        free(dp);
        free(left);
        free(right);
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int j = 0; j < m; j++)
        scanf("%lld", &dp[j]);

    for (int i = 1; i < n; i++) {
        long long value;
        long long best = NEG_INF;

        for (int j = 0; j < m; j++) {
            if (j == 0 || dp[j] - j > best)
                best = dp[j] - j;

            left[j] = best + j;
        }

        best = NEG_INF;

        for (int j = m - 1; j >= 0; j--) {
            if (j == m - 1 || dp[j] + j > best)
                best = dp[j] + j;

            right[j] = best - j;
        }

        for (int j = 0; j < m; j++) {
            scanf("%lld", &value);

            long long previous = left[j] > right[j]
                                 ? left[j] : right[j];

            dp[j] = value + previous;
        }
    }

    long long answer = dp[0];

    for (int j = 1; j < m; j++) {
        if (dp[j] > answer)
            answer = dp[j];
    }

    printf("%lld\n", answer);

    free(dp);
    free(left);
    free(right);

    return 0;
}
