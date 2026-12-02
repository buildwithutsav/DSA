#include <stdio.h>

#define MAX 100000

int arr[MAX];
int n;
long long threshold;

int isValid(int divisor) {
    long long sum = 0;

    for (int i = 0; i < n; i++) {
        sum += ((long long)arr[i] + divisor - 1) / divisor;

        if (sum > threshold)
            return 0;
    }

    return 1;
}

int main(void) {
    scanf("%d %lld", &n, &threshold);

    if (n <= 0 || n > MAX) {
        printf("Invalid input\n");
        return 0;
    }

    int low = 1;
    int high = 0;

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);

        if (arr[i] <= 0) {
            printf("Invalid input\n");
            return 0;
        }

        if (arr[i] > high)
            high = arr[i];
    }

    if (threshold < n) {
        printf("-1\n");
        return 0;
    }

    int answer = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (isValid(mid)) {
            answer = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    printf("%d\n", answer);

    return 0;
}