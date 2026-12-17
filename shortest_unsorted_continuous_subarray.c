
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(void) {
    int n;
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    int *a = malloc((size_t)n * sizeof(int));

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    int left = 0;
    int right = n - 1;

    while (left < n - 1 && a[left] <= a[left + 1])
        left++;

    if (left == n - 1) {
        printf("0\n");
        free(a);
        return 0;
    }

    while (right > 0 && a[right] >= a[right - 1])
        right--;

    int minValue = INT_MAX;
    int maxValue = INT_MIN;

    for (int i = left; i <= right; i++) {
        if (a[i] < minValue)
            minValue = a[i];

        if (a[i] > maxValue)
            maxValue = a[i];
    }

    while (left > 0 && a[left - 1] > minValue)
        left--;

    while (right < n - 1 && a[right + 1] < maxValue)
        right++;

    printf("%d\n", right - left + 1);

    free(a);
    return 0;
}

