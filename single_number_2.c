#include <stdio.h>

int main() {
    int n;
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    int arr[n];

    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    unsigned int answer = 0;

    for (int bit = 0; bit < 32; bit++) {
        int count = 0;

        for (int i = 0; i < n; i++) {
            unsigned int value = (unsigned int)arr[i];

            if ((value >> bit) & 1U)
                count++;
        }

        if (count % 3 != 0)
            answer |= (1U << bit);
    }

    // Convert the 32-bit pattern back to int
    // without relying on an out-of-range cast.
    int result;

    if (answer <= 2147483647U) {
        result = (int)answer;
    } else {
        result = -1 - (int)(~answer);
    }

    printf("%d\n", result);

    return 0;
}