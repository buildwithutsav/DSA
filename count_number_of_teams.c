
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid input\n");
        return 0;
    }

    int *rating = malloc(
        (size_t)(n > 0 ? n : 1) * sizeof(int)
    );

    if (rating == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &rating[i]);

    long long answer = 0;

    for (int j = 0; j < n; j++) {
        long long leftSmaller = 0;
        long long leftGreater = 0;
        long long rightSmaller = 0;
        long long rightGreater = 0;

        for (int i = 0; i < j; i++) {
            if (rating[i] < rating[j])
                leftSmaller++;
            else if (rating[i] > rating[j])
                leftGreater++;
        }

        for (int k = j + 1; k < n; k++) {
            if (rating[k] < rating[j])
                rightSmaller++;
            else if (rating[k] > rating[j])
                rightGreater++;
        }

        answer += leftSmaller * rightGreater;
        answer += leftGreater * rightSmaller;
    }

    printf("%lld\n", answer);

    free(rating);
    return 0;
}
