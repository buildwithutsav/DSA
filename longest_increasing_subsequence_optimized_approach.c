
#include <stdio.h>

int lowerBound(int tails[], int size, int target) {
    int low = 0;
    int high = size;

    while (low < high) {
        int mid = low + (high - low) / 2;

        if (tails[mid] < target)
            low = mid + 1;
        else
            high = mid;
    }

    return low;
}

int main() {
    int n;

    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid array size\n");
        return 1;
    }

    if (n == 0) {
        printf("LIS length: 0\n");
        return 0;
    }

    int a[n];
    int tails[n];
    int length = 0;

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    for (int i = 0; i < n; i++) {
        int pos = lowerBound(tails, length, a[i]);

        tails[pos] = a[i];

        if (pos == length)
            length++;
    }

    printf("LIS length: %d\n", length);

    return 0;
}
