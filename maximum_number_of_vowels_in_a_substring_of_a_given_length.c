
#include <stdio.h>
#include <string.h>

int isVowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' ||
           c == 'o' || c == 'u';
}

int main(void) {
    char s[100005];
    int k;

    scanf("%100000s", s);
    scanf("%d", &k);

    int n = (int)strlen(s);

    if (k < 1 || k > n) {
        printf("Invalid k\n");
        return 0;
    }

    int count = 0;

    for (int i = 0; i < k; i++) {
        if (isVowel(s[i]))
            count++;
    }

    int answer = count;

    for (int i = k; i < n; i++) {
        if (isVowel(s[i - k]))
            count--;

        if (isVowel(s[i]))
            count++;

        if (count > answer)
            answer = count;
    }

    printf("%d\n", answer);
    return 0;
}
