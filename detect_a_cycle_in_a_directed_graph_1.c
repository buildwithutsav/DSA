
#include <stdio.h>

#define MAX 1000

int graph[MAX][MAX];
int state[MAX];

int dfs(int node, int v) {
    state[node] = 1;

    for (int i = 0; i < v; i++) {
        if (!graph[node][i])
            continue;

        if (state[i] == 1)
            return 1;

        if (state[i] == 0) {
            if (dfs(i, v))
                return 1;
        }
    }

    state[node] = 2;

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
    }

    int hasCycle = 0;

    for (int i = 0; i < v; i++) {
        if (state[i] == 0 && dfs(i, v)) {
            hasCycle = 1;
            break;
        }
    }

    if (hasCycle)
        printf("Directed cycle detected\n");
    else
        printf("No directed cycle detected\n");

    return 0;
}
