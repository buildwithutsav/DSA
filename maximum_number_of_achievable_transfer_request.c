#include <stdio.h>

#define MAXN 15
#define MAXR 20

int from[MAXR], to[MAXR];
int balance[MAXN];

int n, requests;
int best = 0;

void solve(int index, int selected) {
    if (index == requests) {
        for (int i = 0; i < n; i++) {
            if (balance[i] != 0)
                return;
        }

        if (selected > best)
            best = selected;

        return;
    }

    /* Upper bound: even selecting every remaining request
       cannot improve on this if it is no better than best. */
    if (selected + requests - index <= best)
        return;

    /* Choice 1: accept this request. */
    balance[from[index]]--;
    balance[to[index]]++;

    solve(index + 1, selected + 1);

    balance[from[index]]++;
    balance[to[index]]--;

    /* Choice 2: reject this request. */
    solve(index + 1, selected);
}

int main(void) {
    scanf("%d %d", &n, &requests);

    if (n <= 0 || n > MAXN ||
        requests < 0 || requests > MAXR) {
        printf("Invalid input\n");
        return 0;
    }

    for (int i = 0; i < requests; i++) {
        scanf("%d %d", &from[i], &to[i]);

        if (from[i] < 0 || from[i] >= n ||
            to[i] < 0 || to[i] >= n) {
            printf("Invalid request\n");
            return 0;
        }
    }

    solve(0, 0);

    printf("%d\n", best);
    return 0;
}