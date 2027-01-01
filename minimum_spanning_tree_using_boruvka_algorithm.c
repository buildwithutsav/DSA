#include <stdio.h>
#include <stdlib.h>

#define MAXV 1000
#define MAXE 100000

typedef struct {
    int u, v;
    int weight;
} Edge;

Edge edges[MAXE];

int parent[MAXV];
int rankArr[MAXV];

int find(int x) {

    if (parent[x] != x) {
        parent[x] = find(parent[x]);
    }

    return parent[x];
}

int unite(int a, int b) {

    a = find(a);
    b = find(b);

    if (a == b) {
        return 0;
    }

    if (rankArr[a] < rankArr[b]) {
        parent[a] = b;
    }
    else if (rankArr[a] > rankArr[b]) {
        parent[b] = a;
    }
    else {
        parent[b] = a;
        rankArr[a]++;
    }

    return 1;
}

int main() {

    int V, E;

    scanf("%d %d", &V, &E);

    if (V <= 0 || V > MAXV ||
        E < 0 || E > MAXE) {

        printf("Invalid graph size\n");
        return 1;
    }

    for (int i = 0; i < E; i++) {

        scanf("%d %d %d",
              &edges[i].u,
              &edges[i].v,
              &edges[i].weight);

        if (edges[i].u < 0 || edges[i].u >= V ||
            edges[i].v < 0 || edges[i].v >= V ||
            edges[i].u == edges[i].v) {

            printf("Invalid edge\n");
            return 1;
        }
    }

    for (int i = 0; i < V; i++) {
        parent[i] = i;
        rankArr[i] = 0;
    }

    int components = V;
    long long mstWeight = 0;

    while (components > 1) {

        int cheapest[MAXV];

        for (int i = 0; i < V; i++) {
            cheapest[i] = -1;
        }

        // Find cheapest outgoing edge for each component.
        for (int i = 0; i < E; i++) {

            int a = find(edges[i].u);
            int b = find(edges[i].v);

            if (a == b) {
                continue;
            }

            if (cheapest[a] == -1 ||
                edges[i].weight <
                edges[cheapest[a]].weight) {

                cheapest[a] = i;
            }

            if (cheapest[b] == -1 ||
                edges[i].weight <
                edges[cheapest[b]].weight) {

                cheapest[b] = i;
            }
        }

        int merged = 0;

        for (int i = 0; i < V; i++) {

            int edgeIndex = cheapest[i];

            if (edgeIndex == -1) {
                continue;
            }

            Edge e = edges[edgeIndex];

            if (unite(e.u, e.v)) {

                mstWeight += e.weight;
                components--;
                merged++;
            }
        }

        if (merged == 0) {
            printf("Graph is disconnected\n");
            return 0;
        }
    }

    printf("%lld\n", mstWeight);

    return 0;
}