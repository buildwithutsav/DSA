
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LEN 101
#define ALPHABET 26

int main(void) {
    int n;
    char words[MAX_WORDS][MAX_LEN];

    scanf("%d", &n);

    if (n <= 0 || n > MAX_WORDS) {
        printf("Invalid input\n");
        return 0;
    }

    int present[ALPHABET] = {0};
    int graph[ALPHABET][ALPHABET] = {0};
    int indegree[ALPHABET] = {0};

    for (int i = 0; i < n; i++) {
        scanf("%100s", words[i]);

        for (int j = 0; words[i][j] != '\0'; j++) {
            if (words[i][j] < 'a' || words[i][j] > 'z') {
                printf("Invalid input\n");
                return 0;
            }

            present[words[i][j] - 'a'] = 1;
        }
    }

    // Build ordering constraints
    for (int i = 0; i < n - 1; i++) {
        int len1 = (int)strlen(words[i]);
        int len2 = (int)strlen(words[i + 1]);

        int j = 0;

        while (j < len1 && j < len2 &&
               words[i][j] == words[i + 1][j]) {
            j++;
        }

        // Invalid prefix ordering
        if (j == len2 && len1 > len2) {
            printf("Invalid order\n");
            return 0;
        }

        if (j < len1 && j < len2) {
            int u = words[i][j] - 'a';
            int v = words[i + 1][j] - 'a';

            if (!graph[u][v]) {
                graph[u][v] = 1;
                indegree[v]++;
            }
        }
    }

    int queue[ALPHABET];
    int front = 0, rear = 0;

    int total = 0;

    for (int i = 0; i < ALPHABET; i++) {
        if (present[i]) {
            total++;

            if (indegree[i] == 0)
                queue[rear++] = i;
        }
    }

    char result[ALPHABET + 1];
    int count = 0;

    while (front < rear) {
        int u = queue[front++];

        result[count++] = (char)('a' + u);

        for (int v = 0; v < ALPHABET; v++) {
            if (graph[u][v]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    queue[rear++] = v;
            }
        }
    }

    result[count] = '\0';

    if (count != total) {
        printf("Invalid order\n");
    } else {
        printf("%s\n", result);
    }

    return 0;
}
