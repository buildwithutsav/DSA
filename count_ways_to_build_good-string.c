
#include <stdio.h>
#include <stdlib.h>

#define MOD 1000000007LL

int main(void) {
    int low, high, zero, one;
    scanf("%d %d %d %d", &low, &high, &zero, &one);

    if (low < 1 || high < low || zero <= 0 || one <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    long long *dp = calloc((size_t)high + 1, sizeof(long long));

    if (dp == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    dp[0] = 1;

    for (int i = 1; i <= high; i++) {
        if (i >= zero)
            dp[i] = (dp[i] + dp[i - zero]) % MOD;

        if (i >= one)
            dp[i] = (dp[i] + dp[i - one]) % MOD;
    }

    long long answer = 0;

    for (int i = low; i <= high; i++)
        answer = (answer + dp[i]) % MOD;

    printf("%lld\n", answer);

    free(dp);
    return 0;
}
