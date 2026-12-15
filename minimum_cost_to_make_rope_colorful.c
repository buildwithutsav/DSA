
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    int n;
    scanf("%d", &n);

    if (n < 0 || n > 100000) {
        printf("Invalid input\n");
        return 0;
    }

    char colors[100005];
    long long *neededTime = malloc(
        (size_t)(n > 0 ? n : 1) * sizeof(long long)
    );

    if (neededTime == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    scanf("%100000s", colors);

    if ((int)strlen(colors) != n) {
        printf("Invalid string length\n");
        free(neededTime);
        return 0;
    }

    for (int i = 0; i < n; i++) {
        scanf("%lld", &neededTime[i]);

        if (neededTime[i] < 0) {
            printf("Invalid removal time\n");
            free(neededTime);
            return 0;
        }
    }

    long long answer = 0;
    int i = 0;

    while (i < n) {
        long long sum = neededTime[i];
        long long maximum = neededTime[i];

        int j = i + 1;

        while (j < n && colors[j] == colors[i]) {
            sum += neededTime[j];

            if (neededTime[j] > maximum)
                maximum = neededTime[j];

            j++;
        }

        answer += sum - maximum;

        i = j;
    }

    printf("%lld\n", answer);

    free(neededTime);

    return 0;
}
