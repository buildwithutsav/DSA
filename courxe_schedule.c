
#include <stdio.h>
#include <stdlib.h>

typedef struct Edge {
    int to;
    struct Edge *next;
} Edge;

int main(void) {
    int n, m;
    scanf("%d %d", &n, &m);

    if (n <= 0 || n > 100000 || m < 0 || m > 1000000) {
        printf("Invalid input\n");
        return 0;
    }

    Edge **adj = calloc((size_t)n, sizeof(Edge *));
    int *indegree = calloc((size_t)n, sizeof(int));
    int *queue = malloc((size_t)n * sizeof(int));

    if (adj == NULL || indegree == NULL || queue == NULL) {
        printf("Memory allocation failed\n");
        free(adj);
        free(indegree);
        free(queue);
        return 1;
    }

    int valid = 1;

    for (int i = 0; i < m; i++) {
        int course, prerequisite;

        scanf("%d %d", &course, &prerequisite);

        if (course < 0 || course >= n ||
            prerequisite < 0 || prerequisite >= n) {
            valid = 0;
            break;
        }

        Edge *edge = malloc(sizeof(Edge));

        if (edge == NULL) {
            valid = 0;
            break;
        }

        edge->to = course;
        edge->next = adj[prerequisite];
        adj[prerequisite] = edge;

        indegree[course]++;
    }

    if (!valid) {
        printf("Invalid input or memory allocation failure\n");
        goto cleanup;
    }

    int front = 0, rear = 0;

    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0)
            queue[rear++] = i;
    }

    int completed = 0;

    while (front < rear) {
        int current = queue[front++];
        completed++;

        Edge *edge = adj[current];

        while (edge != NULL) {
            int next = edge->to;

            indegree[next]--;

            if (indegree[next] == 0)
                queue[rear++] = next;

            edge = edge->next;
        }
    }

    printf("%s\n", completed == n ? "YES" : "NO");

cleanup:
    for (int i = 0; i < n; i++) {
        Edge *edge = adj[i];

        while (edge != NULL) {
            Edge *temp = edge;
            edge = edge->next;
            free(temp);
        }
    }

    free(adj);
    free(indegree);
    free(queue);

    return valid ? 0 : 1;
}
