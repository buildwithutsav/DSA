
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int m, n;

    scanf("%d %d", &m, &n);

    if (m <= 0 || n <= 0 ||
        (size_t)m > 1000000 / (size_t)n) {
        printf("Invalid dimensions\n");
        return 0;
    }

    size_t total = (size_t)m * n;

    long long *grid = malloc(total * sizeof(long long));
    long long *dp = malloc(total * sizeof(long long));

    if (grid == NULL || dp == NULL) {
        printf("Memory allocation failed\n");
        free(grid);
        free(dp);
        return 1;
    }

    for (size_t i = 0; i < total; i++) {
        scanf("%lld", &grid[i]);

        if (grid[i] < 0) {
            printf("Grid values must be non-negative\n");
            free(grid);
            free(dp);
            return 0;
        }
    }

    dp[0] = grid[0];

    // First row
    for (int j = 1; j < n; j++) {
        dp[j] = dp[j - 1] + grid[j];
    }

    // Remaining rows
    for (int i = 1; i < m; i++) {
        size_t row = (size_t)i * n;

        dp[row] = dp[row - n] + grid[row];

        for (int j = 1; j < n; j++) {
            size_t index = row + j;

            long long top = dp[index - n];
            long long left = dp[index - 1];

            dp[index] = grid[index] +
                        (top < left ? top : left);
        }
    }

    printf("%lld\n", dp[total - 1]);

    free(grid);
    free(dp);

    return 0;
}
