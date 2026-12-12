
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    scanf("%d", &n);

    if (n <= 0 || n > 100000) {
        printf("Invalid input\n");
        return 0;
    }

    int *pref = malloc((size_t)n * sizeof(int));

    if (pref == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &pref[i]);

    printf("%d", pref[0]);

    for (int i = 1; i < n; i++) {
        int original = pref[i] ^ pref[i - 1];
        printf(" %d", original);
    }

    printf("\n");

    free(pref);
    return 0;
}
