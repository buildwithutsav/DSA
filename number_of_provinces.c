
#include <stdio.h>
#include <stdlib.h>

void dfs(int **graph, int n, int city, int visited[]) {
    visited[city] = 1;

    for (int i = 0; i < n; i++) {
        if (graph[city][i] == 1 && !visited[i]) {
            dfs(graph, n, i, visited);
        }
    }
}

int main(void) {
    int n;
    scanf("%d", &n);

    if (n <= 0 || n > 10000) {
        printf("Invalid input\n");
        return 0;
    }

    int **graph = malloc((size_t)n * sizeof(int *));

    int *visited = calloc((size_t)n, sizeof(int));

    if (graph == NULL || visited == NULL) {
        printf("Memory allocation failed\n");
        free(graph);
        free(visited);
        return 1;
    }

    int allocated = 0;

    for (int i = 0; i < n; i++) {
        graph[i] = malloc((size_t)n * sizeof(int));

        if (graph[i] == NULL) {
            printf("Memory allocation failed\n");

            for (int j = 0; j < allocated; j++)
                free(graph[j]);

            free(graph);
            free(visited);
            return 1;
        }

        allocated++;

        for (int j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);
    }

    int provinces = 0;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            provinces++;
            dfs(graph, n, i, visited);
        }
    }

    printf("%d\n", provinces);

    for (int i = 0; i < n; i++)
        free(graph[i]);

    free(graph);
    free(visited);

    return 0;
}
