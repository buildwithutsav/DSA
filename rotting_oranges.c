#include <stdio.h>

#define MAX 100

typedef struct {
    int r, c;
} Cell;

int main() {
    int rows, cols;

    scanf("%d %d", &rows, &cols);

    if (rows <= 0 || cols <= 0 ||
        rows > MAX || cols > MAX) {
        printf("Invalid grid size\n");
        return 1;
    }

    int grid[MAX][MAX];
    Cell queue[MAX * MAX];

    int front = 0;
    int rear = 0;
    int fresh = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            scanf("%d", &grid[i][j]);

            if (grid[i][j] < 0 || grid[i][j] > 2) {
                printf("Invalid cell value\n");
                return 1;
            }

            if (grid[i][j] == 2) {
                queue[rear++] = (Cell){i, j};
            }
            else if (grid[i][j] == 1) {
                fresh++;
            }
        }
    }

    int minutes = 0;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (front < rear && fresh > 0) {

        int levelSize = rear - front;
        int rottedThisMinute = 0;

        for (int k = 0; k < levelSize; k++) {

            Cell current = queue[front++];

            for (int d = 0; d < 4; d++) {

                int nr = current.r + dr[d];
                int nc = current.c + dc[d];

                if (nr >= 0 && nr < rows &&
                    nc >= 0 && nc < cols &&
                    grid[nr][nc] == 1) {

                    grid[nr][nc] = 2;
                    fresh--;

                    queue[rear++] = (Cell){nr, nc};

                    rottedThisMinute++;
                }
            }
        }

        if (rottedThisMinute > 0) {
            minutes++;
        }
    }

    if (fresh == 0) {
        printf("%d\n", minutes);
    }
    else {
        printf("-1\n");
    }

    return 0;
}