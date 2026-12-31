#include <stdio.h>
#include <string.h>

#define MAX 1000

int lcs(char a[], char b[]) {
    int m = strlen(a);
    int n = strlen(b);

    int prev[MAX + 1] = {0};
    int curr[MAX + 1] = {0};

    for (int i = 1; i <= m; i++) {

        for (int j = 1; j <= n; j++) {

            if (a[i - 1] == b[j - 1]) {
                curr[j] = 1 + prev[j - 1];
            }
            else {
                curr[j] = (prev[j] > curr[j - 1])
                          ? prev[j]
                          : curr[j - 1];
            }
        }

        for (int j = 0; j <= n; j++) {
            prev[j] = curr[j];
            curr[j] = 0;
        }
    }

    return prev[n];
}

int main() {
    char a[MAX + 1];
    char b[MAX + 1];

    scanf("%1000s", a);
    scanf("%1000s", b);

    printf("%d\n", lcs(a, b));

    return 0;
}