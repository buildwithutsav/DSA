#include <stdio.h>

#define MAX 100000

int main() {

    int n;
    int arr[MAX];

    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid array size\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    int positive = 0;
    int negative = 0;
    int answer = 0;

    for (int i = 0; i < n; i++) {

        int oldPositive = positive;
        int oldNegative = negative;

        if (arr[i] > 0) {

            positive = oldPositive + 1;

            negative = (oldNegative > 0)
                       ? oldNegative + 1
                       : 0;
        }

        else if (arr[i] < 0) {

            positive = (oldNegative > 0)
                       ? oldNegative + 1
                       : 0;

            negative = oldPositive + 1;
        }

        else {

            positive = 0;
            negative = 0;
        }

        if (positive > answer) {
            answer = positive;
        }
    }

    printf("%d\n", answer);

    return 0;
}