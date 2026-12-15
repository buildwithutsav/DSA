
#include <stdio.h>
#include <string.h>

int isVowel(char ch) {
    return ch == 'a' || ch == 'e' ||
           ch == 'i' || ch == 'o' ||
           ch == 'u';
}

int main(void) {
    char s[100005];
    int k;

    scanf("%100000s", s);
    scanf("%d", &k);

    int n = (int)strlen(s);

    if (k <= 0 || k > n) {
        printf("Invalid input\n");
        return 0;
    }

    int count = 0;

    for (int i = 0; i < k; i++) {
        if (isVowel(s[i]))
            count++;
    }

    int maximum = count;

    for (int i = k; i < n; i++) {
        if (isVowel(s[i - k]))
            count--;

        if (isVowel(s[i]))
            count++;

        if (count > maximum)
            maximum = count;
    }

    printf("%d\n", maximum);

    return 0;
}
