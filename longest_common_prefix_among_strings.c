
#include <stdio.h>
#include <string.h>

#define MAX_STRINGS 100
#define MAX_LENGTH 200

int main() {
    int n;
    char s[MAX_STRINGS][MAX_LENGTH];

    scanf("%d", &n);

    if (n <= 0 || n > MAX_STRINGS) {
        printf("Invalid number of strings\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%199s", s[i]);

    int minLength = strlen(s[0]);

    for (int i = 1; i < n; i++) {
        int len = strlen(s[i]);

        if (len < minLength)
            minLength = len;
    }

    int index = 0;

    while (index < minLength) {
        char current = s[0][index];
        int match = 1;

        for (int i = 1; i < n; i++) {
            if (s[i][index] != current) {
                match = 0;
                break;
            }
        }

        if (!match)
            break;

        index++;
    }

    if (index == 0) {
        printf("-1\n");
    } else {
        printf("Longest common prefix: ");

        for (int i = 0; i < index; i++)
            putchar(s[0][i]);

        putchar('\n');
    }

    return 0;
}
