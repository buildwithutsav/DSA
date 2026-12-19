
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long long x;
    long long y;
} Point;

long long absoluteDifference(long long a, long long b) {
    return a >= b ? a - b : b - a;
}

long long distance(Point a, Point b) {
    return absoluteDifference(a.x, b.x) +
           absoluteDifference(a.y, b.y);
}

int main(void) {
    int n;
    scanf("%d", &n);

    if (n <= 0 || n > 10000) {
        printf("Invalid input\n");
        return 0;
    }

    Point *points = malloc((size_t)n * sizeof(Point));
    long long *minCost = malloc(
        (size_t)n * sizeof(long long)
    );

    int *visited = calloc((size_t)n, sizeof(int));

    if (points == NULL || minCost == NULL ||
        visited == NULL) {
        printf("Memory allocation failed\n");

        free(points);
        free(minCost);
        free(visited);

        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%lld %lld", &points[i].x, &points[i].y);

    for (int i = 0; i < n; i++)
        minCost[i] = -1;

    minCost[0] = 0;

    long long answer = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;

        // Find the cheapest unvisited point
        for (int i = 0; i < n; i++) {
            if (!visited[i] &&
                (u == -1 || minCost[i] < minCost[u])) {
                u = i;
            }
        }

        visited[u] = 1;
        answer += minCost[u];

        // Update remaining points
        for (int v = 0; v < n; v++) {
            if (!visited[v]) {
                long long cost = distance(
                    points[u], points[v]
                );

                if (minCost[v] == -1 ||
                    cost < minCost[v]) {
                    minCost[v] = cost;
                }
            }
        }
    }

    printf("%lld\n", answer);

    free(points);
    free(minCost);
    free(visited);

    return 0;
}
