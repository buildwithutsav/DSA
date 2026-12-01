#include <stdio.h>

int main() {
    int n;
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    int piles[n];
    int maximum = 0;

    for (int i = 0; i < n; i++) {
        scanf("%d", &piles[i]);

        if (piles[i] <= 0) {
            printf("Invalid pile\n");
            return 0;
        }

        if (piles[i] > maximum)
            maximum = piles[i];
    }

    int H;
    scanf("%d", &H);

    if (H < n) {
        printf("-1\n");
        return 0;
    }

    int low = 1, high = maximum;
    int answer = maximum;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        long long hours = 0;

        for (int i = 0; i < n; i++) {
            hours += (piles[i] + (long long)mid - 1) / mid;
        }

        if (hours <= H) {
            answer = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    printf("%d\n", answer);

    return 0;
}