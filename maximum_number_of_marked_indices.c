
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

    if (n <= 0 || n % 2 != 0) {
        printf("Invalid input\n");
        return 0;
    }

    int *a = malloc((size_t)n * sizeof(int));

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);

        if (a[i] <= 0) {
            printf("Invalid array value\n");
            free(a);
            return 0;
        }
    }

    qsort(a, n, sizeof(int), compare);

    int i = 0;
    int j = n / 2;
    int pairs = 0;

    while (i < n / 2 && j < n) {
        if (2LL * a[i] <= a[j]) {
            pairs++;
            i++;
            j++;
        } else {
            j++;
        }
    }

    printf("%d\n", pairs * 2);

    free(a);

    return 0;
}
