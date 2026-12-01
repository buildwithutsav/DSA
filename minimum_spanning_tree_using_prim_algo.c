#include <stdio.h>
#include <limits.h>

#define MAX 105

int graph[MAX][MAX];
int exists[MAX][MAX];
int visited[MAX];

int main() {
    int n, m;

    scanf("%d %d", &n, &m);

    if (n <= 0 || n >= MAX || m < 0) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < m; i++) {
        int u, v, w;

        scanf("%d %d %d", &u, &v, &w);

        if (u < 0 || u >= n || v < 0 || v >= n) {
            printf("Invalid edge\n");
            return 0;
        }

        if (!exists[u][v] || w < graph[u][v]) {
            graph[u][v] = w;
            graph[v][u] = w;

            exists[u][v] = 1;
            exists[v][u] = 1;
        }
    }

    int key[MAX];

    for (int i = 0; i < n; i++) {
        key[i] = INT_MAX;
        visited[i] = 0;
    }

    key[0] = 0;

    long long total = 0;

    for (int count = 0; count < n; count++) {

        int u = -1;
        int minimum = INT_MAX;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && key[v] < minimum) {
                minimum = key[v];
                u = v;
            }
        }

        if (u == -1) {
            printf("Graph is disconnected\n");
            return 0;
        }

        visited[u] = 1;
        total += key[u];

        for (int v = 0; v < n; v++) {

            if (exists[u][v] &&
                !visited[v] &&
                graph[u][v] < key[v]) {

                key[v] = graph[u][v];
            }
        }
    }

    printf("%lld\n", total);

    return 0;
}