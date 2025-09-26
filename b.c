#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define wo 100
#define shi 50
#define zuibangda 50

int main() {
    FILE *file = fopen("data.txt", "r");
    if (file == NULL) {
        printf("Error: 文件打开失败\n");
        return 1;
    }

    char line[wo];
    char key[shi];
    char value[zuibangda];
    char input[100];

    while (1) {
        printf("请输入键（输入Quit退出）：");
        scanf("%s", input);
        if (strcmp(input, "Quit") == 0) {
            break;
        }

        rewind(file); // 重置文件指针到开头
        int found = 0;
        while (fgets(line, sizeof(line), file)) {
            sscanf(line, "%[^:]:%s", key, value);
            if (strcmp(key, input) == 0) {
                printf("%s\n", value);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("Error\n");
        }
    }

    fclose(file);
    return 0;
}