#include <stdio.h>

typedef struct 
{
    char number[32];
    int stock;
} Product;

int read_line(char buffer[], int capacity) {
    if (fgets(buffer, capacity, stdin) == NULL) {
        return 0;
    } 
    int is_replace = 0;
    for (int i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] == '\n') {
            
        }
    }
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

int main(void) {

}