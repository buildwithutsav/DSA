
#include <stdio.h>

int searchNearlySorted(int a[], int n, int target) {
    int low = 0, high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (a[mid] == target)
            return mid;

        if (mid > low && a[mid - 1] == target)
            return mid - 1;

        if (mid < high && a[mid + 1] == target)
            return mid + 1;

        if (target < a[mid])
            high = mid - 2;
        else
            low = mid + 2;
    }

    return -1;
}

int main() {
    int n, target;

    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid array size\n");
        return 1;
    }

    int a[n];

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    scanf("%d", &target);

    int result = searchNearlySorted(a, n, target);

    printf("Index: %d\n", result);

    return 0;
}
