
#include <stdio.h>
#include <stdlib.h>

#define MAX 2001
#define INF (1000000000000000LL)

int main(void) {
    int n, k;
    scanf("%d %d", &n, &k);

    if (n <= 0 || n > 1000 || k < 0) {
        printf("Invalid input\n");
        return 0;
    }

    int *a = malloc((size_t)n * sizeof(int));

    long long *dp = malloc(
        ((size_t)n + 1) * sizeof(long long)
    );

    if (a == NULL || dp == NULL) {
        free(a);
        free(dp);
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);

        if (a[i] < 0 || a[i] >= MAX) {
            printf("Invalid array value\n");
            free(a);
            free(dp);
            return 0;
        }
    }

    dp[0] = 0;

    for (int i = 1; i <= n; i++) {
        dp[i] = INF;

        int freq[MAX] = {0};
        long long trimmed = 0;

        for (int j = i - 1; j >= 0; j--) {
            freq[a[j]]++;

            if (freq[a[j]] == 2)
                trimmed += 2;
            else if (freq[a[j]] > 2)
                trimmed++;

            long long cost = dp[j] + k + trimmed;

            if (cost < dp[i])
                dp[i] = cost;
        }
    }

    printf("%lld\n", dp[n]);

    free(a);
    free(dp);

    return 0;
}
