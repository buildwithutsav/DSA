#include <stdio.h>

#define MAX 105

int graph[MAX][MAX];
int path[MAX];
int pathLength = 0;
int n;

void printPaths(int vertex) {

    path[pathLength++] = vertex;

    if (vertex == n - 1) {

        for (int i = 0; i < pathLength; i++)
            printf("%d ", path[i]);

        printf("\n");

    } else {

        for (int next = 0; next < n; next++) {

            if (graph[vertex][next]) {
                printPaths(next);
            }
        }
    }

    pathLength--;
}

int main() {
    int edges;

    scanf("%d %d", &n, &edges);

    if (n <= 0 || n >= MAX || edges < 0) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < edges; i++) {
        int u, v;
        scanf("%d %d", &u, &v);

        if (u < 0 || u >= n || v < 0 || v >= n) {
            printf("Invalid edge\n");
            return 0;
        }

        graph[u][v] = 1;
    }

    printPaths(0);

    return 0;
}