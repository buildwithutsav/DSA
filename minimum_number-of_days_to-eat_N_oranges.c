#include <stdio.h>

#define HASH_SIZE 4096

typedef struct {
    long long key;
    int value;
    int used;
} Entry;

Entry memo[HASH_SIZE];

unsigned int hashValue(long long n) {
    unsigned long long x = (unsigned long long)n;

    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;

    return (unsigned int)(x % HASH_SIZE);
}

int findMemo(long long n, int *result) {
    unsigned int index = hashValue(n);

    while (memo[index].used) {
        if (memo[index].key == n) {
            *result = memo[index].value;
            return 1;
        }

        index = (index + 1) % HASH_SIZE;
    }

    return 0;
}

void insertMemo(long long n, int value) {
    unsigned int index = hashValue(n);

    while (memo[index].used &&
           memo[index].key != n) {
        index = (index + 1) % HASH_SIZE;
    }

    memo[index].used = 1;
    memo[index].key = n;
    memo[index].value = value;
}

int minDays(long long n) {
    if (n <= 1)
        return (int)n;

    int cached;

    if (findMemo(n, &cached))
        return cached;

    int byTwo = (int)(n % 2) + minDays(n / 2);
    int byThree = (int)(n % 3) + minDays(n / 3);

    int answer = 1 + (byTwo < byThree
                      ? byTwo : byThree);

    insertMemo(n, answer);

    return answer;
}

int main(void) {
    long long n;

    scanf("%lld", &n);

    if (n < 0 || n > 1000000000LL) {
        printf("Invalid input\n");
        return 0;
    }

    printf("%d\n", minDays(n));

    return 0;
}