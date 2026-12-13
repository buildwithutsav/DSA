
#include <stdio.h>
#include <stdlib.h>

#define MAX 20001

long long atMost(int a[], int n, int k) {
    if (k < 0)
        return 0;

    int freq[MAX] = {0};
    int left = 0;
    int distinct = 0;

    long long answer = 0;

    for (int right = 0; right < n; right++) {
        if (freq[a[right]] == 0)
            distinct++;

        freq[a[right]]++;

        while (distinct > k) {
            freq[a[left]]--;

            if (freq[a[left]] == 0)
                distinct--;

            left++;
        }

        answer += right - left + 1;
    }

    return answer;
}

int main(void) {
    int n, k;
    scanf("%d %d", &n, &k);

    if (n < 0 || n > 100000 || k <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    int *a = malloc(
        (size_t)(n > 0 ? n : 1) * sizeof(int)
    );

    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);

        if (a[i] <= 0 || a[i] >= MAX) {
            printf("Invalid array value\n");
            free(a);
            return 0;
        }
    }

    long long answer =
        atMost(a, n, k) - atMost(a, n, k - 1);

    printf("%lld\n", answer);

    free(a);
    return 0;
}
