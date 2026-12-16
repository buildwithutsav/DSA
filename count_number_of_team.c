
#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    return (x > y) - (x < y);
}

int lowerBound(int a[], int n, int value) {
    int low = 0, high = n;

    while (low < high) {
        int mid = low + (high - low) / 2;

        if (a[mid] < value)
            low = mid + 1;
        else
            high = mid;
    }

    return low;
}

void update(int bit[], int n, int index, int value) {
    while (index <= n) {
        bit[index] += value;
        index += index & -index;
    }
}

long long query(int bit[], int index) {
    long long sum = 0;

    while (index > 0) {
        sum += bit[index];
        index -= index & -index;
    }

    return sum;
}

int main(void) {
    int n;
    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid input\n");
        return 0;
    }

    int *rating = malloc(
        (size_t)(n > 0 ? n : 1) * sizeof(int)
    );

    int *sorted = malloc(
        (size_t)(n > 0 ? n : 1) * sizeof(int)
    );

    int *left = calloc((size_t)n + 1, sizeof(int));
    int *right = calloc((size_t)n + 1, sizeof(int));

    if (!rating || !sorted || !left || !right) {
        printf("Memory allocation failed\n");
        free(rating);
        free(sorted);
        free(left);
        free(right);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &rating[i]);
        sorted[i] = rating[i];
    }

    qsort(sorted, n, sizeof(int), compare);

    int m = 0;

    for (int i = 0; i < n; i++) {
        if (i == 0 || sorted[i] != sorted[i - 1])
            sorted[m++] = sorted[i];
    }

    for (int i = 0; i < n; i++) {
        int rank = lowerBound(sorted, m, rating[i]) + 1;
        update(right, m, rank, 1);
    }

    long long answer = 0;
    long long leftCount = 0;
    long long rightCount = n;

    for (int j = 0; j < n; j++) {
        int rank = lowerBound(sorted, m, rating[j]) + 1;

        update(right, m, rank, -1);
        rightCount--;

        long long leftSmaller = query(left, rank - 1);
        long long leftGreater = leftCount - leftSmaller;

        long long rightSmaller = query(right, rank - 1);
        long long rightEqualOrSmaller = query(right, rank);
        long long rightEqual = rightEqualOrSmaller - rightSmaller;
        long long rightGreater =
            rightCount - rightSmaller - rightEqual;

        answer += leftSmaller * rightGreater;
        answer += leftGreater * rightSmaller;

        update(left, m, rank, 1);
        leftCount++;
    }

    printf("%lld\n", answer);

    free(rating);
    free(sorted);
    free(left);
    free(right);

    return 0;
}
