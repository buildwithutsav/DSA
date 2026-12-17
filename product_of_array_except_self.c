
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    long long *a = malloc((size_t)n * sizeof(long long));
    long long *answer = malloc((size_t)n * sizeof(long long));

    if (a == NULL || answer == NULL) {
        printf("Memory allocation failed\n");
        free(a);
        free(answer);
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%lld", &a[i]);

    long long prefix = 1;

    for (int i = 0; i < n; i++) {
        answer[i] = prefix;
        prefix *= a[i];
    }

    long long suffix = 1;

    for (int i = n - 1; i >= 0; i--) {
        answer[i] *= suffix;
        suffix *= a[i];
    }

    for (int i = 0; i < n; i++)
        printf("%lld ", answer[i]);

    printf("\n");

    free(a);
    free(answer);

    return 0;
}
