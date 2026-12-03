#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10000
#define LEN 12

char numbers[MAX][LEN];

int compare(const void *a, const void *b) {
    const char *x = (const char *)a;
    const char *y = (const char *)b;

    char xy[2 * LEN];
    char yx[2 * LEN];

    strcpy(xy, x);
    strcat(xy, y);

    strcpy(yx, y);
    strcat(yx, x);

    return strcmp(yx, xy);
}

int main(void) {
    int n;

    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        long long value;
        scanf("%lld", &value);

        if (value < 0 || value > 2147483647LL) {
            printf("Invalid input\n");
            return 0;
        }

        snprintf(numbers[i], LEN, "%lld", value);
    }

    qsort(numbers, n, sizeof(numbers[0]), compare);

    if (strcmp(numbers[0], "0") == 0) {
        printf("0\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        printf("%s", numbers[i]);

    printf("\n");

    return 0;
}