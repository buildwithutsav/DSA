
#include <stdio.h>
#include <stdlib.h>

#define MAXK 100

typedef struct {
    int value;
    int arrayIndex;
    int elementIndex;
} HeapNode;

HeapNode heap[MAXK];
int heapSize = 0;

void swap(HeapNode *a, HeapNode *b) {
    HeapNode temp = *a;
    *a = *b;
    *b = temp;
}

void insert(HeapNode node) {
    int i = heapSize++;
    heap[i] = node;

    while (i > 0) {
        int parent = (i - 1) / 2;

        if (heap[parent].value <= heap[i].value)
            break;

        swap(&heap[parent], &heap[i]);
        i = parent;
    }
}

HeapNode extractMin() {
    HeapNode result = heap[0];

    heapSize--;

    if (heapSize > 0) {
        heap[0] = heap[heapSize];

        int i = 0;

        while (1) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < heapSize &&
                heap[left].value < heap[smallest].value)
                smallest = left;

            if (right < heapSize &&
                heap[right].value < heap[smallest].value)
                smallest = right;

            if (smallest == i)
                break;

            swap(&heap[i], &heap[smallest]);
            i = smallest;
        }
    }

    return result;
}

int main() {
    int k;
    scanf("%d", &k);

    if (k < 0 || k > MAXK) {
        printf("Invalid number of arrays\n");
        return 1;
    }

    int *arrays[MAXK];
    int sizes[MAXK];
    int total = 0;

    for (int i = 0; i < k; i++) {
        scanf("%d", &sizes[i]);

        if (sizes[i] < 0 || total > 100000 - sizes[i]) {
            printf("Invalid array size\n");

            for (int j = 0; j < i; j++)
                free(arrays[j]);

            return 1;
        }

        total += sizes[i];

        arrays[i] = NULL;

        if (sizes[i] > 0) {
            arrays[i] = malloc((size_t)sizes[i] * sizeof(int));

            if (arrays[i] == NULL) {
                printf("Memory allocation failed\n");

                for (int j = 0; j < i; j++)
                    free(arrays[j]);

                return 1;
            }

            for (int j = 0; j < sizes[i]; j++)
                scanf("%d", &arrays[i][j]);

            HeapNode node = {
                arrays[i][0], i, 0
            };

            insert(node);
        }
    }

    int *result = NULL;

    if (total > 0) {
        result = malloc((size_t)total * sizeof(int));

        if (result == NULL) {
            printf("Memory allocation failed\n");

            for (int i = 0; i < k; i++)
                free(arrays[i]);

            return 1;
        }
    }

    int index = 0;

    while (heapSize > 0) {
        HeapNode current = extractMin();

        result[index++] = current.value;

        int nextIndex = current.elementIndex + 1;
        int arrayId = current.arrayIndex;

        if (nextIndex < sizes[arrayId]) {
            HeapNode next = {
                arrays[arrayId][nextIndex],
                arrayId,
                nextIndex
            };

            insert(next);
        }
    }

    printf("Merged array: ");

    for (int i = 0; i < index; i++)
        printf("%d ", result[i]);

    printf("\n");

    free(result);

    for (int i = 0; i < k; i++)
        free(arrays[i]);

    return 0;
}

