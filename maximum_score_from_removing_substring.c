
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

long long removePattern(
    const char *s,
    int n,
    char first,
    char second,
    int score,
    char *result
) {
    int top = 0;
    long long points = 0;

    for (int i = 0; i < n; i++) {
        if (top > 0 &&
            result[top - 1] == first &&
            s[i] == second) {
            top--;
            points += score;
        } else {
            result[top++] = s[i];
        }
    }

    result[top] = '\0';
    return points;
}

int main(void) {
    char s[100005];
    int x, y;

    scanf("%100000s", s);
    scanf("%d %d", &x, &y);

    int n = (int)strlen(s);

    char *firstResult = malloc((size_t)n + 1);
    char *secondResult = malloc((size_t)n + 1);

    if (firstResult == NULL || secondResult == NULL) {
        free(firstResult);
        free(secondResult);
        printf("Memory allocation failed\n");
        return 1;
    }

    long long answer = 0;

    if (x >= y) {
        answer += removePattern(
            s, n, 'a', 'b', x, firstResult
        );

        int remaining = (int)strlen(firstResult);

        answer += removePattern(
            firstResult, remaining, 'b', 'a',
            y, secondResult
        );
    } else {
        answer += removePattern(
            s, n, 'b', 'a', y, firstResult
        );

        int remaining = (int)strlen(firstResult);

        answer += removePattern(
            firstResult, remaining, 'a', 'b',
            x, secondResult
        );
    }

    printf("%lld\n", answer);

    free(firstResult);
    free(secondResult);

    return 0;
}
