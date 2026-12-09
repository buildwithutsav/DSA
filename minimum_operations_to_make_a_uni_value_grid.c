
#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b) {
    long long x = *(const long long *)a;
    long long y = *(const long long *)b;

    return (x > y) - (x < y);
}

long long absolute(long long x) {
    return x < 0 ? -x : x;
}

int main(void) {
    int n, m;
    long long x;

    scanf("%d %d %lld", &n, &m, &x);

    if (n <= 0 || m <= 0 || x <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    size_t total = (size_t)n * (size_t)m;

    if (total > 1000000) {
        printf("Grid too large\n");
        return 0;
    }

    long long *a = malloc(total * sizeof(long long));

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (size_t i = 0; i < total; i++)
        scanf("%lld", &a[i]);

    long long remainder = a[0] % x;

    for (size_t i = 1; i < total; i++) {
        if (a[i] % x != remainder) {
            printf("-1\n");
            free(a);
            return 0;
        }
    }

    qsort(a, total, sizeof(long long), compare);

    long long median = a[total / 2];
    long long answer = 0;

    for (size_t i = 0; i < total; i++) {
        answer += absolute(a[i] - median) / x;
    }

    printf("%lld\n", answer);

    free(a);
    return 0;
}
