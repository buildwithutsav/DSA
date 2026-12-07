#include <stdio.h>
#include <string.h>

#define MAX 100000

int main(void) {
    char str[MAX + 1];

    scanf("%100000s", str);

    int last[3] = {-1, -1, -1};
    int n = (int)strlen(str);

    long long answer = 0;

    for (int i = 0; i < n; i++) {
        if (str[i] < 'a' || str[i] > 'c') {
            printf("Invalid input\n");
            return 0;
        }

        last[str[i] - 'a'] = i;

        int earliest = last[0];

        if (last[1] < earliest)
            earliest = last[1];

        if (last[2] < earliest)
            earliest = last[2];

        if (earliest != -1)
            answer += earliest + 1;
    }

    printf("%lld\n", answer);

    return 0;
}