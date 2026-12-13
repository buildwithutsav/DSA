
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, k;
    scanf("%d %d", &n, &k);

    if (n < 0 || k <= 0) {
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

        if (a[i] <= 0 || (i > 0 && a[i] <= a[i - 1])) {
            printf("Invalid array\n");
            free(a);
            return 0;
        }
    }

    int left = 0;
    int right = n;

    while (left < right) {
        int mid = left + (right - left) / 2;

        long long missing = (long long)a[mid] - mid - 1;

        if (missing < k)
            left = mid + 1;
        else
            right = mid;
    }

    long long answer = (long long)left + k;

    printf("%lld\n", answer);

    free(a);
    return 0;
}
