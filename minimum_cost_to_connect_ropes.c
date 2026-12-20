
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long long *data;
    int size;
    int capacity;
} MinHeap;

void swap(long long *a, long long *b) {
    long long temp = *a;
    *a = *b;
    *b = temp;
}

void insert(MinHeap *heap, long long value) {
    int i = heap->size++;

    heap->data[i] = value;

    while (i > 0) {
        int parent = (i - 1) / 2;

        if (heap->data[parent] <= heap->data[i])
            break;

        swap(&heap->data[parent], &heap->data[i]);
        i = parent;
    }
}

long long extractMin(MinHeap *heap) {
    long long result = heap->data[0];

    heap->data[0] = heap->data[--heap->size];

    int i = 0;

    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < heap->size &&
            heap->data[left] < heap->data[smallest])
            smallest = left;

        if (right < heap->size &&
            heap->data[right] < heap->data[smallest])
            smallest = right;

        if (smallest == i)
            break;

        swap(&heap->data[i], &heap->data[smallest]);
        i = smallest;
    }

    return result;
}

int main(void) {
    int n;
    scanf("%d", &n);

    if (n < 0 || n > 100000) {
        printf("Invalid input\n");
        return 0;
    }

    MinHeap heap;

    heap.capacity = n > 0 ? n : 1;
    heap.size = 0;
    heap.data = malloc(
        (size_t)heap.capacity * sizeof(long long)
    );

    if (heap.data == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        long long length;
        scanf("%lld", &length);

        if (length < 0) {
            printf("Rope lengths must be non-negative\n");
            free(heap.data);
            return 0;
        }

        insert(&heap, length);
    }

    long long totalCost = 0;

    while (heap.size > 1) {
        long long first = extractMin(&heap);
        long long second = extractMin(&heap);

        long long combined = first + second;

        totalCost += combined;

        insert(&heap, combined);
    }

    printf("%lld\n", totalCost);

    free(heap.data);

    return 0;
}
