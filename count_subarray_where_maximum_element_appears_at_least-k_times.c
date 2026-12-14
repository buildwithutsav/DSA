
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, k;
    scanf("%d %d", &n, &k);

    if (n <= 0 || k <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    int *a = malloc((size_t)n * sizeof(int));

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    int maximum = 0;

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);

        if (i == 0 || a[i] > maximum)
            maximum = a[i];
    }

    int left = 0;
    int count = 0;
    long long answer = 0;

    for (int right = 0; right < n; right++) {
        if (a[right] == maximum)
            count++;

        while (count >= k) {
            if (a[left] == maximum)
                count--;

            left++;
        }

        answer += left;
    }

    printf("%lld\n", answer);

    free(a);
    return 0;
}
