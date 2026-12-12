
#include <stdio.h>
#include <stdlib.h>

int feasible(long long t, int a[], int n, long long target) {
    long long trips = 0;

    for (int i = 0; i < n; i++) {
        trips += t / a[i];

        if (trips >= target)
            return 1;
    }

    return 0;
}

int main(void) {
    int n;
    long long totalTrips;

    scanf("%d %lld", &n, &totalTrips);

    if (n <= 0 || totalTrips <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    int *a = malloc((size_t)n * sizeof(int));

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    int minimum = 0;

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);

        if (a[i] <= 0) {
            printf("Invalid input\n");
            free(a);
            return 0;
        }

        if (minimum == 0 || a[i] < minimum)
            minimum = a[i];
    }

    long long low = 1;
    long long high = (long long)minimum * totalTrips;
    long long answer = high;

    while (low <= high) {
        long long mid = low + (high - low) / 2;

        if (feasible(mid, a, n, totalTrips)) {
            answer = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    printf("%lld\n", answer);

    free(a);
    return 0;
}

