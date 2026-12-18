
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    int *temp = malloc((size_t)n * sizeof(int));
    int *answer = calloc((size_t)n, sizeof(int));
    int *stack = malloc((size_t)n * sizeof(int));

    if (temp == NULL || answer == NULL || stack == NULL) {
        printf("Memory allocation failed\n");
        free(temp);
        free(answer);
        free(stack);
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &temp[i]);

    int top = -1;

    for (int i = 0; i < n; i++) {
        while (top >= 0 &&
               temp[i] > temp[stack[top]]) {

            int previous = stack[top--];
            answer[previous] = i - previous;
        }

        stack[++top] = i;
    }

    for (int i = 0; i < n; i++)
        printf("%d ", answer[i]);

    printf("\n");

    free(temp);
    free(answer);
    free(stack);

    return 0;
}
