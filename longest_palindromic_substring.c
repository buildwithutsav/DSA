#include <stdio.h>
#include <string.h>

#define MAX 100005

int expand(char s[], int left, int right, int n) {

    while (left >= 0 &&
           right < n &&
           s[left] == s[right]) {

        left--;
        right++;
    }

    return right - left - 1;
}

int main() {
    char s[MAX];

    scanf("%100000s", s);

    int n = strlen(s);

    int bestStart = 0;
    int bestLength = 1;

    for (int i = 0; i < n; i++) {

        int odd = expand(s, i, i, n);
        int even = expand(s, i, i + 1, n);

        int length = odd > even ? odd : even;

        if (length > bestLength) {
            bestLength = length;
            bestStart = i - (length - 1) / 2;
        }
    }

    for (int i = bestStart; i < bestStart + bestLength; i++)
        printf("%c", s[i]);

    printf("\n");

    return 0;
}