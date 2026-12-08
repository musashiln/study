#include <stdio.h>

typedef struct 
{
    char number[32];
    int stock;
} Product;

int read_line(char buffer[], int capacity);
void test_read_line(void);

int read_line(char buffer[], int capacity) {
    if (fgets(buffer, capacity, stdin) == NULL) {
        return 0;
    } 
    int is_newline = 0;
    for (int i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] == '\n') {
            buffer[i] = '\0';
            is_newline = 1;
        }
    }
    if (is_newline != 1) {
        char next = getchar();
        if (next == EOF || ferror(stdin)) {
            // printf("读取失败\n");
            return 0;
        } 
        if (next != '\n' && next != EOF) {
            while (next != '\n' && next != EOF) {
                next = getchar();
            }
            // printf("输入太长\n");
            return -1;
        }
    }
    return 1;
}

int read_choice() {
    
}

int read_value() {
    
}

int add_product() {

}

int save_warehouse() {

}

int load_warehouse() {

}

// 0123456789012345678901234567890
void test_read_line(void) {
    char line[32];
    
    int read_result = read_line(line, sizeof line);

    if (read_result == 0) {
        printf("读取失败\n");
    } else if (read_result == -1) {
        printf("输入太长");
    } else {
        printf("%s\n", line);
    }
}

int main(void) {
    test_read_line();
}