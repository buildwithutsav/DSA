
#include <stdio.h>

long long sideSum(long long x, long long length) {
    long long descending = x - 1;

    if (length < descending) {
        return length * (2 * x - length - 1) / 2;
    }

    return x * (x - 1) / 2 + (length - descending);
}

int feasible(long long x, long long n,
             long long index, long long maxSum) {
    long long left = sideSum(x, index);
    long long right = sideSum(x, n - index - 1);

    return left + x + right <= maxSum;
}

int main(void) {
    long long n, index, maxSum;
    scanf("%lld %lld %lld", &n, &index, &maxSum);

    if (n <= 0 || index < 0 || index >= n || maxSum < n) {
        printf("Invalid input\n");
        return 0;
    }

    long long low = 1, high = maxSum;
    long long answer = 1;

    while (low <= high) {
        long long mid = low + (high - low) / 2;

        if (feasible(mid, n, index, maxSum)) {
            answer = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    printf("%lld\n", answer);
    return 0;
}
