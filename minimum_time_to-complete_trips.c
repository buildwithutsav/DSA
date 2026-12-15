
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    long long *time = malloc(
        (size_t)n * sizeof(long long)
    );

    if (time == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    long long minimum = 0;

    for (int i = 0; i < n; i++) {
        scanf("%lld", &time[i]);

        if (time[i] <= 0) {
            printf("Invalid time\n");
            free(time);
            return 0;
        }

        if (i == 0 || time[i] < minimum)
            minimum = time[i];
    }

    long long totalTrips;
    scanf("%lld", &totalTrips);

    if (totalTrips <= 0 ||
        minimum > 1000000000000000LL / totalTrips) {
        printf("Invalid input\n");
        free(time);
        return 0;
    }

    long long low = 1;
    long long high = minimum * totalTrips;

    while (low < high) {
        long long mid = low + (high - low) / 2;

        long long trips = 0;

        for (int i = 0; i < n; i++) {
            trips += mid / time[i];

            if (trips >= totalTrips)
                break;
        }

        if (trips >= totalTrips)
            high = mid;
        else
            low = mid + 1;
    }

    printf("%lld\n", low);

    free(time);

    return 0;
}
