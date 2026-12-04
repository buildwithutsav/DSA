#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TICKETS 1000
#define MAX_NODES 2005
#define NAME_LEN 4

typedef struct {
    char name[NAME_LEN];
} Airport;

Airport airports[MAX_NODES];
int destination[MAX_TICKETS];
int nextEdge[MAX_TICKETS];
int head[MAX_NODES];
int edgeCount = 0;
int nodeCount = 0;

int route[MAX_TICKETS + 1];
int routeSize = 0;

int getAirport(char *name) {
    for (int i = 0; i < nodeCount; i++) {
        if (strcmp(airports[i].name, name) == 0)
            return i;
    }

    strcpy(airports[nodeCount].name, name);
    return nodeCount++;
}

void addEdge(int from, int to) {
    destination[edgeCount] = to;
    nextEdge[edgeCount] = head[from];
    head[from] = edgeCount++;
}

void dfs(int node) {
    while (head[node] != -1) {
        int edge = head[node];
        head[node] = nextEdge[edge];

        dfs(destination[edge]);
    }

    route[routeSize++] = node;
}

int main(void) {
    int n;
    char from[NAME_LEN], to[NAME_LEN];

    scanf("%d", &n);

    if (n < 1 || n > MAX_TICKETS) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < MAX_NODES; i++)
        head[i] = -1;

    int sources[MAX_TICKETS];
    int destinations[MAX_TICKETS];

    for (int i = 0; i < n; i++) {
        scanf("%3s %3s", from, to);

        sources[i] = getAirport(from);
        destinations[i] = getAirport(to);
    }

    /*
       Build each source's adjacency list in descending
       destination order so DFS visits the smallest first.
    */
    for (int i = 0; i < n; i++)
        addEdge(sources[i], destinations[i]);

    for (int u = 0; u < nodeCount; u++) {
        for (int e = head[u]; e != -1; e = nextEdge[e]) {
            for (int f = nextEdge[e]; f != -1; f = nextEdge[f]) {
                if (strcmp(airports[destination[e]].name,
                           airports[destination[f]].name) < 0) {
                    int temp = destination[e];
                    destination[e] = destination[f];
                    destination[f] = temp;
                }
            }
        }
    }

    int start = getAirport("JFK");
    dfs(start);

    if (routeSize != n + 1) {
        printf("No valid itinerary\n");
        return 0;
    }

    for (int i = routeSize - 1; i >= 0; i--)
        printf("%s ", airports[route[i]].name);

    printf("\n");
    return 0;
}