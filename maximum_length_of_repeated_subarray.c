
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int m, n;

    scanf("%d", &m);

    if (m <= 0 || m > 100000) {
        printf("Invalid input\n");
        return 0;
    }

    int *a = malloc((size_t)m * sizeof(int));

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < m; i++)
        scanf("%d", &a[i]);

    scanf("%d", &n);

    if (n <= 0 || n > 100000) {
        printf("Invalid input\n");
        free(a);
        return 0;
    }

    int *b = malloc((size_t)n * sizeof(int));

    int *dp = calloc((size_t)n + 1, sizeof(int));
    int *previous = calloc((size_t)n + 1, sizeof(int));

    if (b == NULL || dp == NULL || previous == NULL) {
        printf("Memory allocation failed\n");
        free(a);
        free(b);
        free(dp);
        free(previous);
        return 1;
    }

    for (int j = 0; j < n; j++)
        scanf("%d", &b[j]);

    int answer = 0;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp[j] = previous[j - 1] + 1;

                if (dp[j] > answer)
                    answer = dp[j];
            } else {
                dp[j] = 0;
            }
        }

        int *temp = previous;
        previous = dp;
        dp = temp;

        for (int j = 0; j <= n; j++)
            dp[j] = 0;
    }

    printf("%d\n", answer);

    free(a);
    free(b);
    free(dp);
    free(previous);

    return 0;
}
