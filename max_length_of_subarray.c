
#include <stdio.h>

#define OFFSET 100000
#define SIZE 200001

int main() {
    int n;
    scanf("%d", &n);

    int a[n];

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    int first[SIZE];

    for (int i = 0; i < SIZE; i++)
        first[i] = -2;

    first[OFFSET] = -1;

    int sum = 0;
    int maxLength = 0;

    for (int i = 0; i < n; i++) {
        if (a[i] == 0)
            sum--;
        else if (a[i] == 1)
            sum++;
        else {
            printf("Invalid binary array\n");
            return 1;
        }

        int index = sum + OFFSET;

        if (index < 0 || index >= SIZE) {
            printf("Input exceeds supported size\n");
            return 1;
        }

        if (first[index] != -2) {
            int length = i - first[index];

            if (length > maxLength)
                maxLength = length;
        } else {
            first[index] = i;
        }
    }

    printf("Maximum length: %d\n", maxLength);

    return 0;
}
