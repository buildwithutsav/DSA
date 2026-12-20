
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(void) {
    int n;
    long long target;

    scanf("%d", &n);

    if (n <= 0 || n > 1000000) {
        printf("Invalid input\n");
        return 0;
    }

    long long *a = malloc((size_t)n * sizeof(long long));

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%lld", &a[i]);

        if (a[i] <= 0) {
            printf("All elements must be positive\n");
            free(a);
            return 0;
        }
    }

    scanf("%lld", &target);

    if (target <= 0) {
        printf("Invalid target\n");
        free(a);
        return 0;
    }

    int left = 0;
    int minLength = INT_MAX;
    long long sum = 0;

    for (int right = 0; right < n; right++) {
        sum += a[right];

        while (sum >= target) {
            int length = right - left + 1;

            if (length < minLength)
                minLength = length;

            sum -= a[left];
            left++;
        }
    }

    printf("%d\n", minLength == INT_MAX ? 0 : minLength);

    free(a);
    return 0;
}
