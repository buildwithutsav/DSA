
#include <stdio.h>
#include <string.h>

#define MAX 10

void swap(char *a, char *b) {
    char temp = *a;
    *a = *b;
    *b = temp;
}

void permute(char s[], int left, int right) {
    if (left == right) {
        printf("%s\n", s);
        return;
    }

    for (int i = left; i <= right; i++) {
        swap(&s[left], &s[i]);

        permute(s, left + 1, right);

        swap(&s[left], &s[i]);
    }
}

int main() {
    char s[MAX + 1];

    if (scanf("%10s", s) != 1)
        return 1;

    int n = strlen(s);

    if (n == 0 || n > MAX) {
        printf("Invalid string length\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (s[i] == s[j]) {
                printf("Characters must be distinct\n");
                return 1;
            }
        }
    }

    printf("Permutations:\n");

    permute(s, 0, n - 1);

    return 0;
}
