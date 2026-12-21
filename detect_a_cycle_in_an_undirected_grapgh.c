
#include <stdio.h>
#include <stdlib.h>

#define MAX 1000

int graph[MAX][MAX];
int visited[MAX];

int dfs(int node, int parent, int n) {
    visited[node] = 1;

    for (int i = 0; i < n; i++) {
        if (graph[node][i]) {
            if (!visited[i]) {
                if (dfs(i, node, n))
                    return 1;
            } else if (i != parent) {
                return 1;
            }
        }
    }

    return 0;
}

int main() {
    int v, e;

    scanf("%d %d", &v, &e);

    if (v <= 0 || v > MAX || e < 0) {
        printf("Invalid graph size\n");
        return 1;
    }

    for (int i = 0; i < e; i++) {
        int u, w;
        scanf("%d %d", &u, &w);

        if (u < 0 || u >= v || w < 0 || w >= v) {
            printf("Invalid edge\n");
            return 1;
        }

        graph[u][w] = 1;
        graph[w][u] = 1;
    }

    int hasCycle = 0;

    for (int i = 0; i < v; i++) {
        if (!visited[i]) {
            if (dfs(i, -1, v)) {
                hasCycle = 1;
                break;
            }
        }
    }

    if (hasCycle)
        printf("Cycle detected\n");
    else
        printf("No cycle detected\n");

    return 0;
}
