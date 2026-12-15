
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

    if (n <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    int *a = malloc((size_t)n * sizeof(int));
    long long *prefix = malloc(
        ((size_t)n + 1) * sizeof(long long)
    );

    if (a == NULL || prefix == NULL) {
        free(a);
        free(prefix);
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);

        if (a[i] <= 0) {
            printf("Invalid array value\n");
            free(a);
            free(prefix);
            return 0;
        }
    }

    qsort(a, n, sizeof(int), compare);

    prefix[0] = 0;

    for (int i = 0; i < n; i++)
        prefix[i + 1] = prefix[i] + a[i];

    int q;
    scanf("%d", &q);

    if (q < 0) {
        printf("Invalid query count\n");
        free(a);
        free(prefix);
        return 0;
    }

    while (q--) {
        long long target;
        scanf("%lld", &target);

        int low = 0;
        int high = n;

        while (low < high) {
            int mid = low + (high - low + 1) / 2;

            if (prefix[mid] <= target)
                low = mid;
            else
                high = mid - 1;
        }

        printf("%d\n", low);
    }

    free(a);
    free(prefix);

    return 0;
}
