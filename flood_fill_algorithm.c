
#include <stdio.h>

#define MAX 100

int image[MAX][MAX];

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

void floodFill(int rows, int cols,
               int r, int c,
               int original, int newColor) {

    if (r < 0 || r >= rows || c < 0 || c >= cols)
        return;

    if (image[r][c] != original)
        return;

    image[r][c] = newColor;

    for (int d = 0; d < 4; d++) {
        floodFill(rows, cols,
                  r + dr[d], c + dc[d],
                  original, newColor);
    }
}

int main() {
    int rows, cols;

    scanf("%d %d", &rows, &cols);

    if (rows <= 0 || rows > MAX ||
        cols <= 0 || cols > MAX) {
        printf("Invalid image dimensions\n");
        return 1;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            scanf("%d", &image[i][j]);
    }

    int sr, sc, newColor;

    scanf("%d %d %d", &sr, &sc, &newColor);

    if (sr < 0 || sr >= rows || sc < 0 || sc >= cols) {
        printf("Invalid starting position\n");
        return 1;
    }

    int original = image[sr][sc];

    if (original != newColor)
        floodFill(rows, cols, sr, sc, original, newColor);

    printf("Updated image:\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%d ", image[i][j]);

        printf("\n");
    }

    return 0;
}
