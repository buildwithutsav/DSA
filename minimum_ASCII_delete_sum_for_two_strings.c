#include <stdio.h>
#include <string.h>
#include <limits.h>

#define MAX 1005

int dp[MAX][MAX];

int min(int a, int b) {
    return a < b ? a : b;
}

int main() {
    char a[MAX], b[MAX];

    scanf("%1000s", a);
    scanf("%1000s", b);

    int n = strlen(a);
    int m = strlen(b);

    for (int i = 0; i <= n; i++)
        dp[i][0] = 0;

    for (int j = 0; j <= m; j++)
        dp[0][j] = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {

            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                int deleteA =
                    (unsigned char)a[i - 1] + dp[i - 1][j];

                int deleteB =
                    (unsigned char)b[j - 1] + dp[i][j - 1];

                dp[i][j] = min(deleteA, deleteB);
            }
        }
    }

    printf("%d\n", dp[n][m]);

    return 0;
}