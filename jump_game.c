#include <stdio.h>

int canJump(int arr[], int n) {
    int maxReach = 0;

    for (int i = 0; i < n; i++) {

        if (i > maxReach) {
            return 0;
        }

        if (i > maxReach - arr[i]) {
            maxReach = i + arr[i];
        }

        if (maxReach >= n - 1) {
            return 1;
        }
    }

    return 1;
}

int main() {
    int n;

    scanf("%d", &n);

    if (n <= 0 || n > 100000) {
        printf("Invalid array size\n");
        return 1;
    }

    int arr[100000];

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);

        if (arr[i] < 0) {
            printf("Jump values must be non-negative\n");
            return 1;
        }
    }

    if (canJump(arr, n)) {
        printf("YES\n");
    } else {
        printf("NO\n");
    }

    return 0;
}