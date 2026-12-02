#include <stdio.h>

double average_of_two(int a, int b);

int main() {
    int scores[] = {81, 90};
    double average = average_of_two(scores[0], scores[1]);
    printf("%.1f\n", average);
    if (average == 85.5) {
        printf("通过\n");
    } else {
        printf("失败\n");
    }

    average = average_of_two(80, 90);
    printf("%.1f\n", average);
    if (average == 85.0) {
        printf("通过\n");
    } else {
        printf("失败\n");
    }
}

double average_of_two(int a, int b) {
    int sum = a + b;
    return sum / 2.0;
}