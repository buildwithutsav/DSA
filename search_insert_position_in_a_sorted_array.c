#include <stdio.h>

int searchInsert(int arr[], int n, int target) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] < target) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    return low;
}

int main() {
    int n, target;

    scanf("%d", &n);

    if (n < 0 || n > 100000) {
        printf("Invalid array size\n");
        return 1;
    }

    int arr[100000];

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);

        if (i > 0 && arr[i] <= arr[i - 1]) {
            printf("Array must be strictly increasing\n");
            return 1;
        }
    }

    scanf("%d", &target);

    printf("%d\n", searchInsert(arr, n, target));

    return 0;
}