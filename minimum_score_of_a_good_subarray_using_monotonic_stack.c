
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, k;
    scanf("%d %d", &n, &k);

    if (n <= 0 || k < 0 || k >= n) {
        printf("Invalid input\n");
        return 0;
    }

    int *a = malloc((size_t)n * sizeof(int));
    int *left = malloc((size_t)n * sizeof(int));
    int *right = malloc((size_t)n * sizeof(int));
    int *stack = malloc((size_t)n * sizeof(int));

    if (!a || !left || !right || !stack) {
        free(a);
        free(left);
        free(right);
        free(stack);
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    int top = -1;

    for (int i = 0; i < n; i++) {
        while (top >= 0 && a[stack[top]] >= a[i])
            top--;

        left[i] = (top == -1) ? 0 : stack[top] + 1;
        stack[++top] = i;
    }

    top = -1;

    for (int i = n - 1; i >= 0; i--) {
        while (top >= 0 && a[stack[top]] >= a[i])
            top--;

        right[i] = (top == -1) ? n - 1 : stack[top] - 1;
        stack[++top] = i;
    }

    long long answer = 0;

    for (int i = 0; i < n; i++) {
        if (left[i] <= k && right[i] >= k) {
            long long length = right[i] - left[i] + 1;
            long long score = (long long)a[i] * length;

            if (score > answer)
                answer = score;
        }
    }

    printf("%lld\n", answer);

    free(a);
    free(left);
    free(right);
    free(stack);

    return 0;
}
