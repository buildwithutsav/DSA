
#include <stdio.h>

#define MAX 100001

int main(void) {
    int n;
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    int a[n];
    int freq[MAX] = {0};

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);

        if (a[i] <= 0 || a[i] >= MAX) {
            printf("Invalid input\n");
            return 0;
        }
    }

    int left = 0;
    long long sum = 0;
    long long answer = 0;

    for (int right = 0; right < n; right++) {
        while (freq[a[right]] > 0) {
            sum -= a[left];
            freq[a[left]]--;
            left++;
        }

        sum += a[right];
        freq[a[right]]++;

        if (sum > answer)
            answer = sum;
    }

    printf("%lld\n", answer);

    return 0;
}
