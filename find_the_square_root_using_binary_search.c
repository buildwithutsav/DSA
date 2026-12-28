
#include <stdio.h>

long long integerSqrt(long long n) {
    long long low = 0;
    long long high = n;
    long long answer = 0;

    while (low <= high) {
        long long mid = low + (high - low) / 2;

        if (mid == 0 || mid <= n / mid) {
            answer = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return answer;
}

int main() {
    long long n;
    scanf("%lld", &n);

    if (n < 0) {
        printf("Negative input is not allowed\n");
        return 1;
    }

    printf("Integer square root: %lld\n", integerSqrt(n));

    return 0;
}
