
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

    int *a = malloc((size_t)(n > 0 ? n : 1) * sizeof(int));

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    qsort(a, n, sizeof(int), compare);

    int left = 0;
    int right = (n + 1) / 2;
    int pairs = 0;

    while (left < n / 2 && right < n) {
        if ((long long)a[left] * 2 <= a[right]) {
            pairs++;
            left++;
            right++;
        } else {
            right++;
        }
    }

    printf("%d\n", pairs * 2);

    free(a);
    return 0;
}
