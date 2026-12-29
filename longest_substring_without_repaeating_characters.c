
#include <stdio.h>
#include <string.h>

#define CHARSET 256
#define MAX_LENGTH 100000

int main() {
    char s[MAX_LENGTH + 1];

    if (scanf("%100000s", s) != 1)
        return 1;

    int lastSeen[CHARSET];

    for (int i = 0; i < CHARSET; i++)
        lastSeen[i] = -1;

    int left = 0;
    int maxLength = 0;
    int n = strlen(s);

    for (int right = 0; right < n; right++) {
        unsigned char ch = (unsigned char)s[right];

        if (lastSeen[ch] >= left)
            left = lastSeen[ch] + 1;

        lastSeen[ch] = right;

        int currentLength = right - left + 1;

        if (currentLength > maxLength)
            maxLength = currentLength;
    }

    printf("Longest substring length: %d\n", maxLength);

    return 0;
}
