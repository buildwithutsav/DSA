
#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    return (x > y) - (x < y);
}

int main() {
    int n;

    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid number of trains\n");
        return 1;
    }

    if (n == 0) {
        printf("Minimum platforms required: 0\n");
        return 0;
    }

    int arrival[n], departure[n];

    for (int i = 0; i < n; i++)
        scanf("%d", &arrival[i]);

    for (int i = 0; i < n; i++) {
        scanf("%d", &departure[i]);

        if (arrival[i] > departure[i]) {
            printf("Invalid train timings\n");
            return 1;
        }
    }

    qsort(arrival, n, sizeof(int), compare);
    qsort(departure, n, sizeof(int), compare);

    int i = 0, j = 0;
    int platforms = 0;
    int maximum = 0;

    while (i < n) {
        if (arrival[i] <= departure[j]) {
            platforms++;
            i++;

            if (platforms > maximum)
                maximum = platforms;
        } else {
            platforms--;
            j++;
        }
    }

    printf("Minimum platforms required: %d\n", maximum);

    return 0;
}
