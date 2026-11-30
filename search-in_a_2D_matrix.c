#include <stdio.h>

int main() {
    int rows, cols, target;

    scanf("%d %d", &rows, &cols);

    if (rows <= 0 || cols <= 0) {
        printf("Invalid matrix\n");
        return 0;
    }

    int matrix[rows][cols];

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }

    scanf("%d", &target);

    int low = 0;
    int high = rows * cols - 1;
    int found = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        int r = mid / cols;
        int c = mid % cols;

        if (matrix[r][c] == target) {
            found = 1;
            break;
        } else if (matrix[r][c] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    printf("%s\n", found ? "Found" : "Not Found");

    return 0;
}