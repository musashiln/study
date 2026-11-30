#include "score.h"

#include <stdio.h>
#include <string.h>

int remove_by_name(Student students[], int *count, const char *name) {
    if (*count == 0) {
        return 0;
    }
    int index = find_by_name(students, *count, name);
    if (index == -1) {
        printf("没找到\n");
        return 0;
    }
    for (int i = index; i < *count - 1; i++) {
        strcpy(students[i].name, students[i + 1].name);
        students[i].score = students[i + 1].score;
    }
    (*count)--;
    return 1;
}

int find_top_student(const Student students[], int count) {
    if (count == 0) {
        return -1;
    }
    int max = 0;
    int index = 0;
    for (int i = 0; i < count; i++) {
        if (students[i].score > max) {
            max = students[i].score;
            index = i;
        } 
    }
    return index;
}

int find_bottom_student(const Student students[], int count) {
    if (count == 0) {
        return -1;
    }
    int min = students[0].score;
    int index = 0;
    for (int i = 0; i < count; i++) {
        if (students[i].score < min) {
            min = students[i].score;
            index = i;
        } 
    }
    return index;
}

int avg_score(Student students[], int count, double *result) {
    if (count == 0) {
        return 0;
    }
    double sum = 0;
    for (int i = 0; i < count; i++) {
        sum += (double)students[i].score;
    }
    *result = (double) sum / count;
    return 1;
}

int add_score(Student students[], int *count, int capacity, const char *name, const int score) {
    if (*count >= capacity) {
        printf("数量已满\n");
        return 0;
    }
    if (name[0] == '\0') {
        printf("姓名不能为空\n");
        return 0;
    }
    if (strlen(name) >= sizeof(students[0].name)) {
        return 0;
    }
    if (score < 0 || score > 100) {
        printf("分数必须在0到100之间\n");
        return 0;
    }
    strcpy(students[*count].name, name);
    students[*count].score = score;
    (*count)++;
    return 1;
}

int find_by_name(Student students[], int count, const char *target) {
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].name, target) == 0) {
            return i;
        }
    }
    return -1;
}

int modify_by_name(Student students[], int count, const char *target, int score) {
    if (score < 0 || score > 100) {
        return 0;
    }
    int index = find_by_name(students, count, target);
    if (index == -1) {
        return 0;
    }
    students[index].score = score;
    return 1;
}

void sort_by_score(Student students[], int count) {
    for (int j = 0; j < count - 1; j++) {
        for (int i = 0; i < count - 1 - j; i++) {
            if (students[i].score < students[i + 1].score) {
                Student temp = students[i + 1];
                students[i + 1] = students[i];
                students[i] = temp;
            }
        }
    }
}
