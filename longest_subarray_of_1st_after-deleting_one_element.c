
#include <stdio.h>

int main(void) {
    int n;
    scanf("%d", &n);

    int a[n];
    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    int left = 0, zeros = 0;
    int answer = 0;

    for (int right = 0; right < n; right++) {
        if (a[right] == 0)
            zeros++;

        while (zeros > 1) {
            if (a[left] == 0)
                zeros--;
            left++;
        }

        int lengthAfterDeletion = right - left;
        if (lengthAfterDeletion > answer)
            answer = lengthAfterDeletion;
    }

    printf("%d\n", answer);
    return 0;
}
