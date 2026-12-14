
#include <stdio.h>
#include <string.h>

int main(void) {
    char s[100005];

    scanf("%100000s", s);

    int n = (int)strlen(s);

    if (n == 0) {
        printf("0\n");
        return 0;
    }

    int mismatch0 = 0;
    int mismatch1 = 0;
    int answer = n;

    for (int i = 0; i < 2 * n; i++) {
        char c = s[i % n];

        char expected0 = (i % 2 == 0) ? '0' : '1';
        char expected1 = (i % 2 == 0) ? '1' : '0';

        if (c != expected0)
            mismatch0++;

        if (c != expected1)
            mismatch1++;

        if (i >= n) {
            int old = i - n;
            char oldChar = s[old % n];

            char old0 = (old % 2 == 0) ? '0' : '1';
            char old1 = (old % 2 == 0) ? '1' : '0';

            if (oldChar != old0)
                mismatch0--;

            if (oldChar != old1)
                mismatch1--;
        }

        if (i >= n - 1) {
            if (mismatch0 < answer)
                answer = mismatch0;

            if (mismatch1 < answer)
                answer = mismatch1;
        }
    }

    printf("%d\n", answer);

    return 0;
}
