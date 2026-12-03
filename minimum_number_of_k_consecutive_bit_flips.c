#include <stdio.h>

#define MAX 100000

int bits[MAX];
int flip[MAX];

int main(void) {
    int n, k;

    scanf("%d %d", &n, &k);

    if (n <= 0 || n > MAX || k <= 0 || k > n) {
        printf("-1\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &bits[i]);

        if (bits[i] != 0 && bits[i] != 1) {
            printf("Invalid input\n");
            return 0;
        }
    }

    int active = 0;
    int operations = 0;

    for (int i = 0; i < n; i++) {

        if (i >= k)
            active ^= flip[i - k];

        int current = bits[i] ^ active;

        if (current == 0) {

            if (i + k > n) {
                printf("-1\n");
                return 0;
            }

            active ^= 1;
            flip[i] = 1;
            operations++;
        }
    }

    printf("%d\n", operations);

    return 0;
}