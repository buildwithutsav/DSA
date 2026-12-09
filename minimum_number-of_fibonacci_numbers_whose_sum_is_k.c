
#include <stdio.h>

int main(void) {
    long long k;
    scanf("%lld", &k);

    if (k <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    long long fib[100];
    int count = 0;

    fib[count++] = 1;
    fib[count++] = 2;

    while (fib[count - 1] <= k - fib[count - 2]) {
        fib[count] = fib[count - 1] + fib[count - 2];
        count++;
    }

    int answer = 0;

    for (int i = count - 1; i >= 0; i--) {
        if (fib[i] <= k) {
            k -= fib[i];
            answer++;
        }
    }

    printf("%d\n", answer);

    return 0;
}
