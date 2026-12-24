
#include <stdio.h>

int main() {
    unsigned int n;
    int count = 0;

    scanf("%u", &n);

    unsigned int temp = n;

    while (temp != 0) {
        temp = temp & (temp - 1);
        count++;
    }

    printf("Set bits: %d\n", count);

    return 0;
}
