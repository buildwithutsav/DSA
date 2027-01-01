#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define MAX 100000

int main() {

    int n;
    int32_t arr[MAX];

    scanf("%d", &n);

    if (n <= 0 || n > MAX || n % 3 != 1) {
        printf("Invalid array size\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%" SCNd32, &arr[i]);
    }

    uint32_t answer = 0;

    for (int bit = 0; bit < 32; bit++) {

        int count = 0;

        for (int i = 0; i < n; i++) {

            uint32_t value = (uint32_t)arr[i];

            if ((value >> bit) & 1U) {
                count++;
            }
        }

        if (count % 3 == 1) {
            answer |= (uint32_t)1 << bit;
        }
    }

    int32_t result;

    // Convert the reconstructed 32-bit pattern to signed form.
    if (answer <= INT32_MAX) {
        result = (int32_t)answer;
    }
    else {
        result = -1 - (int32_t)(UINT32_MAX - answer);
    }

    printf("%" PRId32 "\n", result);

    return 0;
}