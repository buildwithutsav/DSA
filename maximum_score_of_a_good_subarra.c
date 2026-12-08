
#include <stdio.h>

int main(void) {
    int n, k;
    scanf("%d %d", &n, &k);

    int a[n];

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    if (n <= 0 || k < 0 || k >= n) {
        printf("Invalid input\n");
        return 0;
    }

    int left = k, right = k;
    int minimum = a[k];

    long long answer = minimum;

    while (left > 0 || right < n - 1) {
        if (left == 0) {
            right++;
        } else if (right == n - 1) {
            left--;
        } else if (a[left - 1] > a[right + 1]) {
            left--;
        } else {
            right++;
        }

        if (a[left] < minimum)
            minimum = a[left];

        if (a[right] < minimum)
            minimum = a[right];

        long long length = right - left + 1;
        long long score = (long long)minimum * length;

        if (score > answer)
            answer = score;
    }

    printf("%lld\n", answer);
    return 0;
}
