#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include "score.h"
#include <assert.h>

int read_choice(int *result);
int read_line(char buffer[], int capacity);
int save_scores(const Student students[], int count, const char *filename);
int load_scores(Student students[], int capacity, int *count, const char *path);
int read_score(int *result);
int count_passed(Student students[], int count);
int count_in_range(const Student students[], int count, int low, int high);

void test_top_bottom(void);
void test_avg_score(void);
void test_count_in_range(void);
void test_add_score(void);
void test_remove_by_name(void);
void test_read_load_scores(void);

int count_in_range(const Student students[], int count, int low, int high) {
    if (count == 0 || low > high) {
        return 0;
    }
    int count_range = 0;
    for (int i = 0; i < count; i++) {
        if (students[i].score >= low && students[i].score <= high) {
            count_range++;
        }
    }
    return count_range;
}

int count_passed(Student students[], int count) {
    if (count == 0) {
        return 0;
    }
    int count_passed = 0;
    for (int i = 0; i < count; i++) {
        if (students[i].score >= 60 && students[i].score <= 100) {
            count_passed++;
        }
    }
    return count_passed;
}


int read_score(int *result) {
    char *end;
    char score_text[32];

    int read_result = read_line(score_text, sizeof score_text);

    if (read_result == 0) {
        return 0;
    }

    if (read_result == -1) {
        return -1;
    }

    long value = strtol(score_text, &end, 10);

    if (end == score_text || *end != '\0' || value < 0 || value > 100) {
        puts("请输入 0 到 100 之间的整数");
        return -1;
    }

    *result = (int)value;

    return 1;
}

int load_scores(Student students[], int capacity, int *count, const char *path) {
    *count = 0;

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        if (errno == ENOENT) {
            return 0;
        } else {
            return -1;
        }
    }

    char line[128];
    int ok = 1;

    while (*count < capacity && fgets(line, sizeof line, fp) != NULL) {
        char *newline = strchr(line, '\n');
        if (newline != NULL) {
            *newline = '\0';
        } else if (!feof(fp)) {
            // 如果没找到换行，但 feof(fp) 为真，说明这次读取已经碰到文件结尾，可以继续解析这条没有换行的最后一行
            ok = -1;
            break;
        }

        char *tab = strchr(line, '\t');
        if (tab == NULL) {
            ok = -1;
            break;
        }

        *tab = '\0';
        char *name = line;
        char *score_text = tab + 1;

        char *end;
        long value = strtol(score_text, &end, 10);

        if (end == score_text || *end != '\0' || value < 0 || value > 100) {
            ok = -1;
            break;
        }

        int score = (int)value;

        if (name[0] == '\0' || score_text[0] == '\0' ||
            strchr(score_text, '\t') != NULL ||
            strlen(name) >= sizeof students[0].name) {
            ok = -1;
            break;
        }

        strcpy(students[*count].name, name);
        students[*count].score = score;
        (*count)++;
    }

    if ((ok == 1) && (*count == capacity)) {
        if (fgets(line, sizeof line, fp) != NULL) {
            ok = -1;
        }
    }

    if (ferror(fp)) {
        ok = -1;
    }
    if (fclose(fp) != 0) {
        ok = -1;
    }

    return ok;
}

int save_scores(const Student students[], int count, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }
    for (int i = 0; i < count; i++) {
        if (fprintf(fp, "%s\t%d\n", students[i].name, students[i].score) < 0) {
            fclose(fp);
            return 0;
        }
    }
    if (fclose(fp) != 0) {
        return 0;
    }
    return 1;
}

int read_line(char buffer[], int capacity) {
    if (fgets(buffer, capacity, stdin) == NULL) {
        return 0;
    }
    int found_newline = 0;
    for (int i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] == '\n') {
            buffer[i] = '\0';
            found_newline = 1;
        }
    }
    if (!found_newline) {
        int ch = getchar();
        if (ch == EOF && ferror(stdin)) {
            printf("读取失败\n");
            return 0;
        }
        if (ch != '\n' && ch != EOF) {
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);

            printf("输入太长\n");
            return -1;
        }
    }
    return 1;
}

int read_choice(int *result) {

    while (1) {
    
        char line[32];
    
        int read_result = read_line(line, sizeof line);

        if (read_result == 0) {
            return 0;
        } else if (read_result == -1) {
            continue;
        } else {
            // printf("[%s]\n", line);
        
            char *end;
            long choice = strtol(line, &end, 10);
        
            if (end == line || *end != '\0' || choice < 1 || choice > 8) {
                printf("输入无效\n");
            } else {
                // printf("%ld\n", choice);
                *result = (int)choice;
                break;
            }
        }  
    }
    return 1;
}

void test_count_in_range(void)
{
    Student students[] = {
        {"A", 59},
        {"B", 60},
        {"C", 75},
        {"D", 89},
        {"E", 90}
    };

    int count = (int)(sizeof students / sizeof students[0]);

    assert(count_in_range(students, count, 60, 89) == 3);
    assert(count_in_range(students, count, 60, 60) == 1);
    assert(count_in_range(students, count, 89, 60) == 0);
    assert(count_in_range(students, 0, 60, 89) == 0);
    assert(count_in_range(students, count, 59, 90) == 5);

    printf("count_in_range 测试通过\n");
}

void test_avg_score(void)
{
    Student students[] = {
        {"A", 60},
        {"B", 80},
        {"C", 100}
    };

    double result = 0.0;
    int count = (int)(sizeof students / sizeof students[0]);

    assert(avg_score(students, count, &result) == 1);
    assert(result == 80.0);

    result = 123.0;
    assert(avg_score(students, 0, &result) == 0);
    assert(result == 123.0);

    result = 0.0;
    assert(avg_score(students, 1, &result) == 1);
    assert(result == 60.0);

    printf("avg_score 测试通过\n");
}

void test_top_bottom(void)
{
    Student students[] = {
        {"Alice", 85},
        {"Bob", 92},
        {"Carol", 67},
        {"David", 92}
    };

    int count = (int)(sizeof students / sizeof students[0]);

    assert(find_top_student(students, count) == 1);
    assert(find_bottom_student(students, count) == 2);

    assert(find_top_student(students, 0) == -1);
    assert(find_bottom_student(students, 0) == -1);

    printf("top/bottom 测试通过\n");
}

void test_add_score(void) {

    Student students[2] = {{"Alice", 85}};
    int count = 1;
    
    int ok = add_score(students, &count, 2, "", 70);
    assert(ok == 0);
    assert(count == 1);
    assert(strcmp(students[0].name, "Alice") == 0);
    assert(students[0].score == 85);

    ok = add_score(students, &count, 2, "Bob", 101);
    assert(ok == 0);
    assert(count == 1);
    assert(strcmp(students[0].name, "Alice") == 0);
    assert(students[0].score == 85);

    ok = add_score(students, &count, 2, "Bob", 100);
    assert(ok == 1);
    assert(count == 2);
    assert(strcmp(students[1].name, "Bob") == 0);
    assert(students[1].score == 100);

    ok = add_score(students, &count, 2, "Carol", 90);
    assert(ok == 0);
    assert(count == 2);
    assert(strcmp(students[0].name, "Alice") == 0);
    assert(students[0].score == 85);
    assert(strcmp(students[1].name, "Bob") == 0);
    assert(students[1].score == 100);

    printf("add_score 测试通过\n");
}

void test_remove_by_name(void) {
    Student students[3] = {{"Alice", 85}, {"Bob", 70}, {"Carol", 93}};
    int count = 3;

    int result = remove_by_name(students, &count, "Bob");
    assert(result == 1);
    assert(count == 2);
    assert(strcmp(students[0].name, "Alice") == 0);
    assert(students[0].score == 85);
    assert(strcmp(students[1].name, "Carol") == 0);
    assert(students[1].score == 93);

    result = remove_by_name(students, &count, "Bob");
    assert(result == 0);
    assert(count == 2);
    assert(strcmp(students[0].name, "Alice") == 0);
    assert(students[0].score == 85);
    assert(strcmp(students[1].name, "Carol") == 0);
    assert(students[1].score == 93);

    printf("remove_by_name 测试通过\n");
}

void test_read_load_scores(void) {
    Student students[2] = {{"Alice", 85}, {"Bob", 70}};
    int count = 2;

    int result = save_scores(students, count, "test.txt");
    assert(result == 1);

    Student temp[2];
    int loaded_count = 0;
    result = load_scores(temp, 2, &loaded_count, "test.txt");
    assert(result == 1);
    assert(loaded_count == 2);
    assert(strcmp(temp[0].name, "Alice") == 0);
    assert(temp[0].score == 85);
    assert(strcmp(temp[1].name, "Bob") == 0);
    assert(temp[1].score == 70);

    printf("read_load_scores 测试通过\n");
}

void run_tests(void) {

    test_count_in_range();
    test_avg_score();
    test_top_bottom();
    test_add_score();
    test_remove_by_name();
    test_read_load_scores();
}

int main(int argc, char *argv[]) {

    Student students[4];
    int count = 0;
    int capacity = (int)(sizeof(students) / sizeof(students[0]));

    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
        run_tests();
        return 0;
    }

    int is_load = load_scores(students, capacity, &count, "./score.txt");
    if (is_load == 1) {
        printf("恢复成功\n");
    } else if (is_load == 0) {
        printf("文件不存在\n");
    } else if (is_load == -1) {
        printf("其他打开错误或加载失败\n");
        return 1;
    }

     while (1) {
        puts("1. 查看成绩");
        puts("2. 新增");
        puts("3. 查询");
        puts("4. 修改");
        puts("5. 删除");
        puts("6. 及格人数统计");
        puts("7. 统计指定区间");
        puts("8. 退出");

        int selected;
        if (!read_choice(&selected)) {
            break;
        }

        if (selected == 1) {
            if (count == 0) {
                printf("暂无成绩\n");
                continue;
            }

            Student temp[count];
            for (int i = 0; i < count; i++) {
                temp[i].score = students[i].score;
                strcpy(temp[i].name, students[i].name);
            }

            sort_by_score(temp, count);

            for (int i = 0; i < count; i++) {
                printf("找到：%s %d\n", temp[i].name, temp[i].score);
            }

            double result = 0;
            int is_avg = avg_score(students, count, &result);
            if (is_avg) {
                printf("平均分：%.2f\n", result);
            } else {
                printf("人数为0\n");
            }

            int top_index = find_top_student(students, count);
            if (top_index != -1) {
                printf("最高分是 %s %d\n", students[top_index].name, students[top_index].score);
            } else {
                printf("人数为0\n");
            }

            int bottom_index = find_bottom_student(students, count);
            if (bottom_index!= -1) {
                printf("最低分是 %s %d\n", students[bottom_index].name, students[bottom_index].score);
            } else {
                printf("人数为0\n");
            }

            
        } else if (selected == 2) {
            if (count == capacity) {
                    printf("学生已满\n");
                    continue;
            }

            printf("输入姓名：\n");

            char name[32];
            int read_result = read_line(name, sizeof name);

            if (read_result == 0) {
                break;
            }

            if (read_result == -1) {
                continue;
            }

            int result = 0;
            int score = 0;

            printf("输入成绩：\n");
            int is_read_score = read_score(&result);
            if (is_read_score == 1) {
                score = (int)result;
            } else if (is_read_score == 0) {
                break;
            } else if (is_read_score == -1)  {
                continue;
            }

            int is_added = add_score(students, &count, capacity, name, score);

            if (is_added) {
                printf("已输入姓名：%s\n", name);
                printf("已输入成绩：%d\n", score);
            }

        } else if (selected == 3) {
            printf("执行查找\n");
            printf("输入查找姓名：\n");
            char target[32];
            int read_result = read_line(target, sizeof target);

            if (read_result == 0) {
                break;
            }

            if (read_result == -1) {
                continue;
            }
            int index = find_by_name(students, count, target);
            if (index != -1) {
                printf("找到：姓名 %s，成绩 %d\n", students[index].name, students[index].score);
            } else {
                printf("没找到\n");
            }
        } else if (selected == 4) {
            printf("输入姓名：");
            char name[32];
            int read_result = read_line(name, sizeof name);

            if (read_result == 0) {
                break;
            }

            if (read_result == -1) {
                continue;
            }

            int index = find_by_name(students, count, name);

            if (index == -1) {
                printf("未找到\n");
                continue;
            }

            int result = 0;
            int score = 0;
            printf("输入成绩：\n");
            int is_read_score = read_score(&result);
            if (is_read_score == 1) {
                score = (int)result;
            } else if (is_read_score == 0) {
                break;
            } else if (is_read_score == -1)  {
                continue;
            }

            int is_modify = modify_by_name(students, count, name, score);

            if (is_modify) {
                printf("修改成功\n");
                printf("修改后：姓名 %s 成绩 %d\n", name, score);
            } else {
                printf("修改失败\n");
            }

        } else if (selected == 5) {
            printf("输入姓名：");
            char name[32];
            int read_result = read_line(name, sizeof name);

            if (read_result == 0) {
                break;
            }

            if (read_result == -1) {
                continue;
            }
            int is_removed = remove_by_name(students, &count, name);
            if (is_removed) {
                printf("删除成功\n");
            }
        } else if (selected == 6) {
            int count_result = count_passed(students, count);
            printf("及格人数是：%d\n", count_result); 
        } else if (selected == 7) {
            int result = 0;
            int low = 0;
            printf("输入最低成绩：\n");
            int is_read_score = read_score(&result);
            if (is_read_score == 1) {
                low = (int)result;
            } else if (is_read_score == 0) {
                break;
            } else if (is_read_score == -1)  {
                continue;
            }

            result = 0;
            int high = 0;
            printf("输入最高成绩：\n");
            is_read_score = read_score(&result);
            if (is_read_score == 1) {
                high = (int)result;
            } else if (is_read_score == 0) {
                break;
            } else if (is_read_score == -1)  {
                continue;
            }

            int count_result = count_in_range(students, count, low, high);
            printf("区间内人数是：%d\n", count_result); 
        } else if (selected == 8) {
            int is_saved = save_scores(students, count, "./score.txt");
            if (is_saved) {
                printf("保存成功\n");
            } else {
                printf("保存失败，成绩仍在内存中\n");
                continue;
            }
            printf("退出程序\n");
            break;
        }

    }

}