
#include <stdio.h>

#define MAX 100001

int main(void) {
    int n;
    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid input\n");
        return 0;
    }

    int even[MAX] = {0};
    int odd[MAX] = {0};

    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);

        if (x < 0 || x >= MAX) {
            printf("Invalid value\n");
            return 0;
        }

        if (i % 2 == 0)
            even[x]++;
        else
            odd[x]++;
    }

    if (n <= 1) {
        printf("0\n");
        return 0;
    }

    int e1 = -1, e2 = -1;
    int o1 = -1, o2 = -1;

    for (int i = 0; i < MAX; i++) {
        if (e1 == -1 || even[i] > even[e1]) {
            e2 = e1;
            e1 = i;
        } else if (e2 == -1 || even[i] > even[e2]) {
            e2 = i;
        }

        if (o1 == -1 || odd[i] > odd[o1]) {
            o2 = o1;
            o1 = i;
        } else if (o2 == -1 || odd[i] > odd[o2]) {
            o2 = i;
        }
    }

    int evenCandidates[2] = {e1, e2};
    int oddCandidates[2] = {o1, o2};

    int best = 0;

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (evenCandidates[i] != oddCandidates[j]) {
                int kept =
                    even[evenCandidates[i]] +
                    odd[oddCandidates[j]];

                if (kept > best)
                    best = kept;
            }
        }
    }

    printf("%d\n", n - best);

    return 0;
}
