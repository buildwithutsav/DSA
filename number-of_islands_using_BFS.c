
#include <stdio.h>

#define MAX 100

int grid[MAX][MAX];
int visited[MAX][MAX];

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

typedef struct {
    int r, c;
} Cell;

void bfs(int rows, int cols, int sr, int sc) {
    Cell queue[MAX * MAX];
    int front = 0, rear = 0;

    queue[rear++] = (Cell){sr, sc};
    visited[sr][sc] = 1;

    while (front < rear) {
        Cell current = queue[front++];

        for (int d = 0; d < 4; d++) {
            int nr = current.r + dr[d];
            int nc = current.c + dc[d];

            if (nr >= 0 && nr < rows &&
                nc >= 0 && nc < cols &&
                grid[nr][nc] == 1 &&
                !visited[nr][nc]) {

                visited[nr][nc] = 1;
                queue[rear++] = (Cell){nr, nc};
            }
        }
    }
}

int main() {
    int rows, cols;

    scanf("%d %d", &rows, &cols);

    if (rows <= 0 || rows > MAX ||
        cols <= 0 || cols > MAX) {
        printf("Invalid grid dimensions\n");
        return 1;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &grid[i][j]);

            if (grid[i][j] != 0 && grid[i][j] != 1) {
                printf("Grid must contain only 0 and 1\n");
                return 1;
            }
        }
    }

    int islands = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == 1 && !visited[i][j]) {
                islands++;
                bfs(rows, cols, i, j);
            }
        }
    }

    printf("Number of islands: %d\n", islands);

    return 0;
}
