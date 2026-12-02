#include <stdio.h>

#define MAX 100000

int flowers[MAX];
int n, m, k;

int canMake(int day) {
    int bouquets = 0;
    int consecutive = 0;

    for (int i = 0; i < n; i++) {
        if (flowers[i] <= day) {
            consecutive++;

            if (consecutive == k) {
                bouquets++;
                consecutive = 0;
            }
        } else {
            consecutive = 0;
        }

        if (bouquets >= m)
            return 1;
    }

    return 0;
}

int main(void) {
    scanf("%d %d %d", &n, &m, &k);

    if (n <= 0 || n > MAX || m <= 0 || k <= 0) {
        printf("-1\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &flowers[i]);

    if ((long long)m * k > n) {
        printf("-1\n");
        return 0;
    }

    int low = flowers[0];
    int high = flowers[0];

    for (int i = 1; i < n; i++) {
        if (flowers[i] < low)
            low = flowers[i];

        if (flowers[i] > high)
            high = flowers[i];
    }

    int answer = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (canMake(mid)) {
            answer = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    printf("%d\n", answer);
    return 0;
}