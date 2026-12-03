#include <stdio.h>
#include <stdlib.h>

#define MAX 100000

int arr[MAX];
int maxDeque[MAX];
int minDeque[MAX];

int main(void) {
    int n, limit;

    scanf("%d %d", &n, &limit);

    if (n <= 0 || n > MAX || limit < 0) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    int maxFront = 0, maxRear = 0;
    int minFront = 0, minRear = 0;

    int left = 0;
    int answer = 0;

    for (int right = 0; right < n; right++) {

        while (maxRear > maxFront &&
               arr[maxDeque[maxRear - 1]] < arr[right])
            maxRear--;

        maxDeque[maxRear++] = right;

        while (minRear > minFront &&
               arr[minDeque[minRear - 1]] > arr[right])
            minRear--;

        minDeque[minRear++] = right;

        while ((long long)arr[maxDeque[maxFront]] -
               arr[minDeque[minFront]] > limit) {

            if (maxDeque[maxFront] == left)
                maxFront++;

            if (minDeque[minFront] == left)
                minFront++;

            left++;
        }

        int length = right - left + 1;

        if (length > answer)
            answer = length;
    }

    printf("%d\n", answer);

    return 0;
}