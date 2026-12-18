
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int candidates[MAX];
int combination[MAX];

void backtrack(
    int n,
    int start,
    int remaining,
    int depth
) {
    if (remaining == 0) {
        for (int i = 0; i < depth; i++)
            printf("%d ", combination[i]);

        printf("\n");
        return;
    }

    for (int i = start; i < n; i++) {
        if (candidates[i] > remaining)
            break;

        combination[depth] = candidates[i];

        // Reuse the same candidate
        backtrack(
            n,
            i,
            remaining - candidates[i],
            depth + 1
        );
    }
}

int compare(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    return (x > y) - (x < y);
}

int main(void) {
    int n, target;

    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &candidates[i]);

        if (candidates[i] <= 0) {
            printf("Candidates must be positive\n");
            return 0;
        }
    }

    scanf("%d", &target);

    if (target < 0) {
        printf("Invalid target\n");
        return 0;
    }

    qsort(candidates, n, sizeof(int), compare);

    for (int i = 1; i < n; i++) {
        if (candidates[i] == candidates[i - 1]) {
            printf("Candidates must be distinct\n");
            return 0;
        }
    }

    if (target == 0) {
        printf("(empty combination)\n");
    } else {
        backtrack(n, 0, target, 0);
    }

    return 0;
}
