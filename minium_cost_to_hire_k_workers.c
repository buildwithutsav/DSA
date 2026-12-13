
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long long quality;
    long long wage;
} Worker;

int compare(const void *a, const void *b) {
    const Worker *x = a;
    const Worker *y = b;

    long long left = x->wage * y->quality;
    long long right = y->wage * x->quality;

    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

void heapPush(long long heap[], int *size, long long value) {
    int i = ++(*size);
    heap[i] = value;

    while (i > 1 && heap[i] > heap[i / 2]) {
        long long temp = heap[i];
        heap[i] = heap[i / 2];
        heap[i / 2] = temp;
        i /= 2;
    }
}

long long heapPop(long long heap[], int *size) {
    long long result = heap[1];
    heap[1] = heap[(*size)--];

    int i = 1;

    while (1) {
        int largest = i;
        int left = 2 * i;
        int right = 2 * i + 1;

        if (left <= *size && heap[left] > heap[largest])
            largest = left;

        if (right <= *size && heap[right] > heap[largest])
            largest = right;

        if (largest == i)
            break;

        long long temp = heap[i];
        heap[i] = heap[largest];
        heap[largest] = temp;

        i = largest;
    }

    return result;
}

int main(void) {
    int n, k;
    scanf("%d %d", &n, &k);

    if (n <= 0 || k <= 0 || k > n) {
        printf("Invalid input\n");
        return 0;
    }

    Worker *workers = malloc((size_t)n * sizeof(Worker));
    long long *heap = malloc((size_t)(n + 1) * sizeof(long long));

    if (workers == NULL || heap == NULL) {
        free(workers);
        free(heap);
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%lld", &workers[i].quality);

    for (int i = 0; i < n; i++)
        scanf("%lld", &workers[i].wage);

    for (int i = 0; i < n; i++) {
        if (workers[i].quality <= 0 || workers[i].wage < 0) {
            printf("Invalid input\n");
            free(workers);
            free(heap);
            return 0;
        }
    }

    qsort(workers, n, sizeof(Worker), compare);

    int heapSize = 0;
    long long qualitySum = 0;
    double answer = 1e100;

    for (int i = 0; i < n; i++) {
        heapPush(heap, &heapSize, workers[i].quality);
        qualitySum += workers[i].quality;

        if (heapSize > k)
            qualitySum -= heapPop(heap, &heapSize);

        if (heapSize == k) {
            double ratio =
                (double)workers[i].wage / workers[i].quality;

            double cost = ratio * qualitySum;

            if (cost < answer)
                answer = cost;
        }
    }

    printf("%.2f\n", answer);

    free(workers);
    free(heap);

    return 0;
}
