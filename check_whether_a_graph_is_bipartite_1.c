
#include <stdio.h>

#define MAX 1000

int graph[MAX][MAX];
int color[MAX];
int queue[MAX];

int main() {
    int v, e;

    scanf("%d %d", &v, &e);

    if (v <= 0 || v > MAX || e < 0) {
        printf("Invalid graph size\n");
        return 1;
    }

    for (int i = 0; i < v; i++)
        color[i] = -1;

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

    int bipartite = 1;

    for (int start = 0; start < v && bipartite; start++) {
        if (color[start] != -1)
            continue;

        int front = 0, rear = 0;

        queue[rear++] = start;
        color[start] = 0;

        while (front < rear && bipartite) {
            int current = queue[front++];

            for (int i = 0; i < v; i++) {
                if (!graph[current][i])
                    continue;

                if (color[i] == -1) {
                    color[i] = 1 - color[current];
                    queue[rear++] = i;
                } else if (color[i] == color[current]) {
                    bipartite = 0;
                    break;
                }
            }
        }
    }

    if (bipartite)
        printf("Graph is bipartite\n");
    else
        printf("Graph is not bipartite\n");

    return 0;
}
