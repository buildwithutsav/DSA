#include <stdio.h>

#define MAXV 1000
#define MAXE 100000

int head[MAXV];
int to[MAXE];
int nextEdge[MAXE];
int edgeCount = 0;

int state[MAXV];

void addEdge(int u, int v) {
    to[edgeCount] = v;
    nextEdge[edgeCount] = head[u];
    head[u] = edgeCount;
    edgeCount++;
}

int dfs(int node) {
    if (state[node] == 1)
        return 0;

    if (state[node] == 2)
        return 1;

    if (state[node] == 3)
        return 0;

    state[node] = 1;

    for (int e = head[node]; e != -1; e = nextEdge[e]) {
        int neighbor = to[e];

        if (!dfs(neighbor)) {
            state[node] = 3;
            return 0;
        }
    }

    state[node] = 2;
    return 1;
}

int main(void) {
    int V, E;

    scanf("%d %d", &V, &E);

    if (V < 1 || V > MAXV || E < 0 || E > MAXE) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < V; i++)
        head[i] = -1;

    for (int i = 0; i < E; i++) {
        int u, v;
        scanf("%d %d", &u, &v);

        if (u < 0 || u >= V || v < 0 || v >= V) {
            printf("Invalid edge\n");
            return 0;
        }

        addEdge(u, v);
    }

    printf("Safe nodes: ");

    for (int i = 0; i < V; i++) {
        if (dfs(i))
            printf("%d ", i);
    }

    printf("\n");

    return 0;
}