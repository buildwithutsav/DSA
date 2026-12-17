
#include <stdio.h>
#include <string.h>

#define MAX 1005
#define LEN 9

int differsByOne(const char *a, const char *b) {
    int differences = 0;

    for (int i = 0; i < 8; i++) {
        if (a[i] != b[i])
            differences++;
    }

    return differences == 1;
}

int main(void) {
    char start[LEN], end[LEN];
    char bank[MAX][LEN];

    int n;
    scanf("%8s", start);
    scanf("%8s", end);
    scanf("%d", &n);

    if (n < 0 || n >= MAX) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        scanf("%8s", bank[i]);

    if (strcmp(start, end) == 0) {
        printf("0\n");
        return 0;
    }

    int targetFound = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(bank[i], end) == 0)
            targetFound = 1;
    }

    if (!targetFound) {
        printf("-1\n");
        return 0;
    }

    int visited[MAX] = {0};
    int queue[MAX];
    int front = 0, rear = 0;

    // Special case: start may not be in the bank.
    // The queue stores bank indices; -1 represents start.
    queue[rear++] = -1;

    int mutations = 0;

    while (front < rear) {
        int levelSize = rear - front;

        for (int j = 0; j < levelSize; j++) {
            int current = queue[front++];

            const char *currentGene =
                (current == -1) ? start : bank[current];

            if (strcmp(currentGene, end) == 0) {
                printf("%d\n", mutations);
                return 0;
            }

            for (int i = 0; i < n; i++) {
                if (!visited[i] &&
                    differsByOne(currentGene, bank[i])) {

                    visited[i] = 1;
                    queue[rear++] = i;
                }
            }
        }

        mutations++;
    }

    printf("-1\n");
    return 0;
}
