
#include <stdio.h>

int firstOccurrence(int a[], int n, int target) {
    int low = 0, high = n - 1;
    int answer = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (a[mid] == target) {
            answer = mid;
            high = mid - 1;
        } else if (a[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return answer;
}

int lastOccurrence(int a[], int n, int target) {
    int low = 0, high = n - 1;
    int answer = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (a[mid] == target) {
            answer = mid;
            low = mid + 1;
        } else if (a[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return answer;
}

int main() {
    int n, target;

    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid array size\n");
        return 1;
    }

    int a[n];

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    scanf("%d", &target);

    printf("First occurrence: %d\n",
           firstOccurrence(a, n, target));

    printf("Last occurrence: %d\n",
           lastOccurrence(a, n, target));

    return 0;
}
