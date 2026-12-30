
#include <stdio.h>

int main() {
    int n;
    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid number of houses\n");
        return 1;
    }

    long long prev2 = 0;
    long long prev1 = 0;

    for (int i = 0; i < n; i++) {
        long long money;
        scanf("%lld", &money);

        if (money < 0) {
            printf("House values must be non-negative\n");
            return 1;
        }

        long long take = prev2 + money;
        long long skip = prev1;

        long long current = take > skip ? take : skip;

        prev2 = prev1;
        prev1 = current;
    }

    printf("Maximum money: %lld\n", prev1);

    return 0;
}
