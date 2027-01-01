#include <stdio.h>

#define MAX 100000
#define MOD 1000000007LL

int main() {
    int n;
    static int arr[MAX];
    static int stack[MAX];
    static int left[MAX];
    static int right[MAX];

    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid array size\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);

        if (arr[i] < 0) {
            printf("Elements must be non-negative\n");
            return 1;
        }
    }

    int top = -1;

    // Previous strictly smaller element.
    for (int i = 0; i < n; i++) {

        while (top >= 0 && arr[stack[top]] >= arr[i]) {
            top--;
        }

        left[i] = (top == -1) ? i + 1 : i - stack[top];

        stack[++top] = i;
    }

    top = -1;

    // Next smaller or equal element.
    for (int i = n - 1; i >= 0; i--) {

        while (top >= 0 && arr[stack[top]] > arr[i]) {
            top--;
        }

        right[i] = (top == -1) ? n - i : stack[top] - i;

        stack[++top] = i;
    }

    long long answer = 0;

    for (int i = 0; i < n; i++) {

        long long contribution =
            (long long)arr[i] * left[i] % MOD;

        contribution = contribution * right[i] % MOD;

        answer = (answer + contribution) % MOD;
    }

    printf("%lld\n", answer);

    return 0;
}