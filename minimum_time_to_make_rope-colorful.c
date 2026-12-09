
#include <stdio.h>
#include <string.h>

int main(void) {
    char colors[100005];
    int time[100005];

    scanf("%100000s", colors);

    int n = (int)strlen(colors);

    for (int i = 0; i < n; i++)
        scanf("%d", &time[i]);

    long long answer = 0;
    int i = 0;

    while (i < n) {
        long long sum = 0;
        int maximum = 0;
        int j = i;

        while (j < n && colors[j] == colors[i]) {
            sum += time[j];

            if (time[j] > maximum)
                maximum = time[j];

            j++;
        }

        answer += sum - maximum;
        i = j;
    }

    printf("%lld\n", answer);

    return 0;
}
