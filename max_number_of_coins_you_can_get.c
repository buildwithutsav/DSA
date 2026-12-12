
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

    if (n <= 0 || n > 100000) {
        printf("Invalid input\n");
        return 0;
    }

    int size = 3 * n;

    int *a = malloc((size_t)size * sizeof(int));

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < size; i++)
        scanf("%d", &a[i]);

    qsort(a, size, sizeof(int), compare);

    long long answer = 0;
    int left = 0;
    int right = size - 1;

    for (int i = 0; i < n; i++) {
        right--;              // Friend takes largest
        answer += a[right];   // You take second largest
        right--;              // Discard your pile
        left++;               // Third person takes smallest
    }

    printf("%lld\n", answer);

    free(a);
    return 0;
}
