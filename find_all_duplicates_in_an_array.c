#include <stdio.h>
#include <stdlib.h>

#define MAX 100000

int arr[MAX];

int main(void) {
    int n;

    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);

        if (arr[i] < 1 || arr[i] > n) {
            printf("Invalid input\n");
            return 0;
        }
    }

    printf("Duplicates: ");

    int found = 0;

    for (int i = 0; i < n; i++) {
        int value = abs(arr[i]);
        int index = value - 1;

        if (arr[index] < 0) {
            printf("%d ", value);
            found = 1;
        } else {
            arr[index] = -arr[index];
        }
    }

    if (!found)
        printf("None");

    printf("\n");

    return 0;
}