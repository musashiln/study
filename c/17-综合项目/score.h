#ifndef SCORE_H
#define SCORE_H

typedef struct
{
    char name[32];
    int score;
} Student;

int add_score(Student students[], int *count, int capacity, const char *name, const int score);
int find_by_name(Student students[], int count, const char *target);
int modify_by_name(Student students[], int count, const char *target, int score);
int avg_score(Student students[], int count, double *result);
int find_top_student(const Student students[], int count);
int find_bottom_student(const Student students[], int count);
void sort_by_score(Student students[], int count);
int remove_by_name(Student students[], int *count, const char *name);

#endif