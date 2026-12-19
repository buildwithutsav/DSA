
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char *s = malloc(2005);

    if (s == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    scanf("%2000s", s);

    int n = (int)strlen(s);

    if (n == 0) {
        printf("0\n");
        free(s);
        return 0;
    }

    if (n > 2000) {
        printf("Input too long\n");
        free(s);
        return 0;
    }

    unsigned char *pal = calloc(
        (size_t)n * n, sizeof(unsigned char)
    );

    int *dp = malloc(
        ((size_t)n + 1) * sizeof(int)
    );

    if (pal == NULL || dp == NULL) {
        printf("Memory allocation failed\n");
        free(s);
        free(pal);
        free(dp);
        return 1;
    }

    dp[0] = 0;

    for (int i = 1; i <= n; i++)
        dp[i] = i;

    for (int end = 0; end < n; end++) {
        for (int start = 0; start <= end; start++) {

            if (s[start] == s[end] &&
                (end - start <= 1 ||
                 pal[(size_t)(start + 1) * n + end - 1])) {

                pal[(size_t)start * n + end] = 1;

                int cuts = dp[start] + 1;

                if (cuts < dp[end + 1])
                    dp[end + 1] = cuts;
            }
        }
    }

    printf("%d\n", dp[n] - 1);

    free(s);
    free(pal);
    free(dp);

    return 0;
}
