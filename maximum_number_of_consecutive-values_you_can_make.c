
#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    return (x > y) - (x < y);
}

int main(void) {
    int n;
    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid input\n");
        return 0;
    }

    int *a = malloc(
        (size_t)(n > 0 ? n : 1) * sizeof(int)
    );

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);

        if (a[i] <= 0) {
            printf("Invalid coin value\n");
            free(a);
            return 0;
        }
    }

    qsort(a, n, sizeof(int), compare);

    long long reach = 1;

    for (int i = 0; i < n; i++) {
        if (a[i] > reach)
            break;

        reach += a[i];
    }

    printf("%lld\n", reach);

    free(a);
    return 0;
}
