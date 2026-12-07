#include <stdio.h>

int convertToMinutes(int hours, int minutes) {
    return hours * 60 + minutes;
}

int main(void) {
    int h1, m1, h2, m2;

    if (scanf("%d:%d", &h1, &m1) != 2 ||
        scanf("%d:%d", &h2, &m2) != 2) {
        printf("Invalid input\n");
        return 0;
    }

    if (h1 < 0 || h1 > 23 || h2 < 0 || h2 > 23 ||
        m1 < 0 || m1 > 59 || m2 < 0 || m2 > 59) {
        printf("Invalid time\n");
        return 0;
    }

    int current = convertToMinutes(h1, m1);
    int correct = convertToMinutes(h2, m2);

    if (correct < current) {
        printf("Correct time must not be earlier\n");
        return 0;
    }

    int difference = correct - current;

    int operations = 0;

    operations += difference / 60;
    difference %= 60;

    operations += difference / 15;
    difference %= 15;

    operations += difference / 5;
    difference %= 5;

    operations += difference;

    printf("%d\n", operations);

    return 0;
}