#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct
{
    char name[20];
    int id;
    int score;
} s_t;


// 1. 设计一个s_t *get_memeory_addr()函数,要求在堆区为上述结构体分配空间。
// 2. 设计一个void input_student(s_t *s)函数，要求用户从键盘输入数据给s中的变量。
// 3. 设计一个void optput_student(s_t *s)函数，要求输出用户输入的数据。
// 4. 设计一个main()函数调用上述数据。

s_t *get_memeory_addr(void) {
    s_t *addr = (s_t *)malloc(sizeof(s_t));
    if (addr == NULL) {
        printf("get_memeory_addr failed!\n");
        return NULL;
    }
    memset(addr, 0, sizeof(s_t));
    return addr;
}

void input_student(s_t *s) {
    scanf("%19s %d %d", s->name, &(s->id), &(s->score));
}

void optput_student(s_t *s) {
    printf("%s %d %d\n", s->name, s->id, s->score);
}

int main() {
    s_t *s = get_memeory_addr();
    if (s == NULL) {
        return 1;
    }
    input_student(s);
    optput_student(s);
    free(s);
    s = NULL;
    return 0;
}