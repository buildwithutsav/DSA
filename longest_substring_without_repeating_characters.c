
#include <stdio.h>
#include <string.h>

int main(void) {
    char s[100005];

    scanf("%100000s", s);

    int last[256];

    for (int i = 0; i < 256; i++)
        last[i] = -1;

    int left = 0;
    int answer = 0;
    int n = (int)strlen(s);

    for (int right = 0; right < n; right++) {
        unsigned char c = (unsigned char)s[right];

        if (last[c] >= left)
            left = last[c] + 1;

        last[c] = right;

        int length = right - left + 1;

        if (length > answer)
            answer = length;
    }

    printf("%d\n", answer);

    return 0;
}
