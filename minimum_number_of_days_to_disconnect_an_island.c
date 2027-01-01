#include <stdio.h>

#define MAX 30

int grid[MAX][MAX];
int rows, cols;

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

void dfs(int r, int c, int visited[MAX][MAX]) {

    visited[r][c] = 1;

    for (int d = 0; d < 4; d++) {

        int nr = r + dr[d];
        int nc = c + dc[d];

        if (nr >= 0 && nr < rows &&
            nc >= 0 && nc < cols &&
            grid[nr][nc] == 1 &&
            !visited[nr][nc]) {

            dfs(nr, nc, visited);
        }
    }
}

int countIslands() {

    int visited[MAX][MAX] = {0};
    int count = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            if (grid[i][j] == 1 && !visited[i][j]) {

                count++;

                dfs(i, j, visited);
            }
        }
    }

    return count;
}

int main() {

    scanf("%d %d", &rows, &cols);

    if (rows <= 0 || cols <= 0 ||
        rows > MAX || cols > MAX) {

        printf("Invalid grid size\n");
        return 1;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            scanf("%d", &grid[i][j]);

            if (grid[i][j] != 0 && grid[i][j] != 1) {
                printf("Invalid grid value\n");
                return 1;
            }
        }
    }

    if (countIslands() != 1) {
        printf("0\n");
        return 0;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            if (grid[i][j] == 1) {

                grid[i][j] = 0;

                if (countIslands() != 1) {
                    printf("1\n");
                    return 0;
                }

                grid[i][j] = 1;
            }
        }
    }

    printf("2\n");

    return 0;
}