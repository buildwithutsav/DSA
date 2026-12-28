
#include <stdio.h>
#include <limits.h>

int main() {
    int n;
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid array size\n");
        return 1;
    }

    long long a[n];
    long long dp[n];

    for (int i = 0; i < n; i++) {
        scanf("%lld", &a[i]);
        dp[i] = a[i];
    }

    long long maximum = LLONG_MIN;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (a[j] < a[i] &&
                dp[j] <= LLONG_MAX - a[i]) {

                long long candidate = dp[j] + a[i];

                if (candidate > dp[i])
                    dp[i] = candidate;
            }
        }

        if (dp[i] > maximum)
            maximum = dp[i];
    }

    printf("Maximum increasing subsequence sum: %lld\n",
           maximum);

    return 0;
}
