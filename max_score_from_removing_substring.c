
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long removePair(
    char *s, int n,
    char first, char second,
    int points
) {
    int top = 0;
    long long score = 0;

    for (int i = 0; i < n; i++) {
        if (top > 0 &&
            s[top - 1] == first &&
            s[i] == second) {

            top--;
            score += points;
        } else {
            s[top++] = s[i];
        }
    }

    s[top] = '\0';

    return score;
}

int main(void) {
    char *s = malloc(100005);

    if (s == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    int x, y;

    scanf("%100000s", s);
    scanf("%d %d", &x, &y);

    if (x < 0 || y < 0) {
        printf("Invalid input\n");
        free(s);
        return 0;
    }

    int n = (int)strlen(s);
    long long answer = 0;

    if (x >= y) {
        answer += removePair(s, n, 'a', 'b', x);

        n = (int)strlen(s);

        answer += removePair(s, n, 'b', 'a', y);
    } else {
        answer += removePair(s, n, 'b', 'a', y);

        n = (int)strlen(s);

        answer += removePair(s, n, 'a', 'b', x);
    }

    printf("%lld\n", answer);

    free(s);
    return 0;
}
