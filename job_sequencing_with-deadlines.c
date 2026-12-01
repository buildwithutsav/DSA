#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int deadline;
    int profit;
} Job;

int compare(const void *a, const void *b) {
    const Job *x = a;
    const Job *y = b;

    if (x->profit > y->profit) return -1;
    if (x->profit < y->profit) return 1;

    return 0;
}

int main() {
    int n;
    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid input\n");
        return 0;
    }

    Job jobs[n];
    int maxDeadline = 0;

    for (int i = 0; i < n; i++) {
        scanf("%d %d",
              &jobs[i].deadline,
              &jobs[i].profit);

        if (jobs[i].deadline < 0 || jobs[i].profit < 0) {
            printf("Invalid job\n");
            return 0;
        }

        if (jobs[i].deadline > maxDeadline)
            maxDeadline = jobs[i].deadline;
    }

    qsort(jobs, n, sizeof(Job), compare);

    int slots[maxDeadline + 1];

    for (int i = 0; i <= maxDeadline; i++)
        slots[i] = 0;

    int count = 0;
    long long totalProfit = 0;

    for (int i = 0; i < n; i++) {

        int lastSlot = jobs[i].deadline;

        if (lastSlot > n)
            lastSlot = n;

        for (int j = lastSlot; j >= 1; j--) {

            if (slots[j] == 0) {
                slots[j] = 1;
                count++;
                totalProfit += jobs[i].profit;
                break;
            }
        }
    }

    printf("%d %lld\n", count, totalProfit);

    return 0;
}