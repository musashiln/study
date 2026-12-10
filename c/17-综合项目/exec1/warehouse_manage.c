#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

typedef struct 
{
    int number;
    int stock;
} Product;

int read_line(char buffer[], int capacity);
int read_value(int *result);
int read_choice(int *result);
int inbound(Product products[],int *count, int capacity, int number, int in_stock, int *index);
int outbound(Product products[],int *count, int number, int out_stock, int *index);
int search(Product products[], int count, int number, int *result);
int save_warehouse(char *filename, Product product[], int count);
int load_warehouse(char *filename, Product product[], int capacity, int *count);

void test_read_line(void);
void test_save(void);
void test_load(void);
void test_inbound(void);
void test_outbound(void);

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
            printf("读取失败\n");
            return 0;
        } 
        if (next != '\n' && next != EOF) {
            while (next != '\n' && next != EOF) {
                next = getchar();
            }
            printf("输入太长\n");
            return -1;
        }
    }
    return 1;
}

int read_choice(int *result) {
    while (1) {
        int read_result = read_value(result);
        if (read_result != 1) {
            continue;
        } else {
            if (*result < 1 || *result > 5) {
                printf("输入无效\n");
                continue;
            }
        }
        break;
    }
    return 1;
}

int read_value(int *result) {
    char line[32];
    int read_result = read_line(line, sizeof line);
    if (read_result == 0) {
        return 0;
    } else if (read_result == -1) {
        return -1;
    }
    char *end;
    long value = strtol(line, &end, 10);
    if (line == end || *end != '\0') {
        return -1;
    }
    *result = (int)value;
    return 1;
}

int inbound(Product products[],int *count, int capacity, int number, int in_stock, int *index) {
    if (in_stock <= 0) {
        return 0;
    }
    if (*count > capacity) {
        return 0;
    }
    for (int i = 0; i < *count; i++) {
        if (number == products[i].number) {
            products[i].stock += in_stock;
            *index = i;
            return 1;
        }
    }
    if (*count == capacity) {
        return 0;
    }
    products[*count].number = number;
    products[*count].stock = in_stock;
    *index = *count;
    (*count)++;
    return 1;
}

int outbound(Product products[],int *count, int number, int out_stock, int *index) {
    if (out_stock <= 0) {
        return 0;
    }
    for (int i = 0; i < *count; i++) {
        if (number == products[i].number) {
            if (products[i].stock >= out_stock) {
                products[i].stock -= out_stock;
                *index = i;
                return 1;
            } else {
                return 0;
            }
        }
    }
    return 0;
}

int search(Product products[], int count, int number, int *result) {
    for (int i = 0; i < count; i++) {
        if (number == products[i].number) {
            *result = products[i].stock;
            return 1;
        }
    }
    return 0;
}

int save_warehouse(char *filename, Product product[], int count) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return -1;
    }
    for (int i = 0; i < count; i++) {
        int write_result = fprintf(fp, "%d\t%d\n", product[i].number, product[i].stock);
        if (write_result < 0) {
            fclose(fp);
            return 0;
        }
    }
    if (fclose(fp) != 0) {
        return 0;
    } 
    return 1;
}

int load_warehouse(char *filename, Product product[], int capacity, int *count) {
    *count = 0;

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        if (errno == ENOENT) {
            return 0;
        } else {
            return -1;
        }
    }
    char line[32];
    int load_result = 1;

    while (*count < capacity && fgets(line, sizeof line, fp) != NULL) {
        char *newline = strchr(line, '\n');
        if (newline == NULL && feof(fp) != 1) {
            load_result = -1;
            break;
        }
        if (newline != NULL) {
            *newline = '\0';
        }

        char *tab = strchr(line, '\t');
        if (tab == NULL) {
            load_result = -1;
            break;
        }
        *tab = '\0';
        char *number_text = line;
        char *stock_text = tab + 1;

        if (stock_text == NULL) {
            load_result = -1;
            break;
        }
        if (number_text[0] == '\0' || stock_text[0] == '\0' || strchr(stock_text, '\t') != NULL) {
            load_result = -1;
            break;
        }

        char *end;
        int number = (int)strtol(number_text, &end, 10);
        if (end == number_text || *end != '\0') {
            load_result = -1;
            break;
        }
        int stock = (int)strtol(stock_text, &end, 10);
        if (end == stock_text || *end != '\0') {
            load_result = -1;
            break;
        }

        product[*count].number = number;
        product[*count].stock = stock;
        (*count)++;
    }
    if (*count == capacity && load_result == 1) {
        if (fgets(line, sizeof line, fp) != NULL) {
            load_result = -1;
        }
    }
    if (ferror(fp)) {
        load_result = -1;
    }
    if (fclose(fp) != 0) {
        load_result = -1;
    }
    return load_result;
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

void test_save(void) {
    Product products[] = {
        {101, 3},
        {102, 1},
        {103, 2}
    };
    int count = (int) (sizeof(products) / sizeof(products[0]));
    int sava_result = save_warehouse("D:\\Code\\study\\c\\warehouse_test.txt", products, count);

    assert(sava_result == 1);

    printf("save测试通过\n");
}

void test_load(void) {
    Product products[4];
    int count = 0;
    int capacity = (int) (sizeof(products) / sizeof(products[0]));
    int load_result = load_warehouse("D:\\Code\\study\\c\\warehouse_test.txt", products, capacity, &count);

    assert(load_result == 1);
    assert(products[0].number == 101 && products[0].stock == 3);
    assert(products[1].number == 102 && products[1].stock == 1);
    assert(products[2].number == 103 && products[2].stock == 2);

    printf("load测试通过\n");
}

void test_inbound(void) {
    Product products[] = {
        {101, 3},
        {102, 1},
        {103, 2}
    };
    int count = (int) (sizeof(products) / sizeof(products[0]));
    int capacity = 5;
    int number = 103;
    int stock = 5;
    int index = -1;
    int add_result = inbound(products, &count, capacity, number, stock, &index);
    
    assert(add_result == 1);
    assert(index == 2);
    assert(products[0].number == 101 && products[0].stock == 3);
    assert(products[1].number == 102 && products[1].stock == 1);
    assert(products[2].number == 103 && products[2].stock == 7);
    
    printf("add测试通过\n");
}

void test_outbound(void) {
    Product products[] = {
        {101, 3},
        {102, 1},
        {103, 2}
    };
    int count = (int) (sizeof(products) / sizeof(products[0]));
    int index = -1;
    int out_result = outbound(products, &count, 101, 2, &index);

    assert(out_result == 1);
    assert(index == 0);
    assert(products[0].number == 101 && products[0].stock == 1);
    assert(products[1].number == 102 && products[1].stock == 1);
    assert(products[2].number == 103 && products[2].stock == 2);
    
    printf("out测试通过\n");
}

void test(void) {
    // test_read_line();
    test_save();
    test_load();
    test_inbound();
    test_outbound();
}

int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
        test();
        return 0;
    }

    Product products[3];
    int capacity = (int) (sizeof(products) / sizeof(products[0]));
    int count = 0;

    int load_result = load_warehouse("D:\\Code\\study\\c\\warehouse.txt", products, capacity, &count);
    if (load_result == 0) {
        printf("文件不存在\n");
    } else if (load_result == -1) {
        printf("恢复失败\n");
        return -1;
    } else {
        printf("恢复成功\n");
    }

    while (1)
    {
        printf("1.入库\n");
        printf("2.出库\n");
        printf("3.查库存\n");
        printf("4.查看仓库\n");
        printf("5.退出\n");

        int choice = 0;
        int read_result = read_choice(&choice);
        
        if (choice == 1) {
            int number;
            int in_stock;
            printf("输入编号：\n");
            int read_number = read_value(&number);
            if (read_number != 1) {
                break;
            }
            printf("入库数量：\n"); 
            int read_stock = read_value(&in_stock);
            if (read_stock != 1) {
                break;
            } 
            int index = -1;
            int in_result = inbound(products, &count, capacity, number, in_stock, &index);

            if (in_result == 0) {
                printf("库存已满\n");
                break;
            } else {
                printf("入库成功：编号 %d 库存 %d\n", products[index].number, products[index].stock);
                continue;
            }
        } else if (choice == 2) {
            int number;
            int in_stock;
            printf("输入编号：\n");
            int read_number = read_value(&number);
            if (read_number != 1) {
                break;
            } 
            printf("出库数量：\n"); 
            int read_stock = read_value(&in_stock);
            if (read_stock != 1) {
                break;
            }
            int index = -1;
            int out_result = outbound(products, &count, number, in_stock, &index);

            if (out_result == 0) {
                printf("出库失败\n");
                break;
            } else {
                printf("出库成功：编号 %d 库存 %d\n", products[index].number, products[index].stock);
                continue;
            }
        } else if (choice == 3) {
            int number;
            int stock;
            printf("输入编号：\n");
            int read_number = read_value(&number);
            if (read_number != 1) {
                break;
            }
            int search_result = search(products, count, number, &stock);
            if (search_result == 0) {
                printf("查找失败\n");
            } else {
                printf("编号 %d 的产品，库存为 %d\n", number, stock);
            }
            continue;
        } else if (choice == 4) {
            for (int i = 0; i < count; i++) {
                printf("编号 %d 的产品，库存为 %d\n", products[i].number, products[i].stock);
                continue;
            }
        } else if (choice == 5) {
            int save_result = save_warehouse("D:\\Code\\study\\c\\warehouse.txt", products, count);
            if (save_result != 1) {
                printf("保存失败\n");
                break;
            } else {
                printf("保存成功\n");
            }
            break;
        }
    }
    
}