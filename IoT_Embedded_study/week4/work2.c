#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
写出下列类型的创建,判满,插入输出
顺序表之判空，删除
*/

#define MAX 10 

//实际学生的存储
struct student
{
   char name[20];
   int  id;
   int  age;
};

typedef struct student datatype_t;

typedef struct{
    datatype_t buf[MAX]; //定义数组记录班级学生每个学生的信息。
    int n; //学生实际到来的个数。
}seqlist_t;

seqlist_t *create_empty_seqlist() {
    seqlist_t *st = (seqlist_t *)malloc(sizeof(seqlist_t));
    if (st == NULL) {
        printf("malloc memory failed!\n");
        return NULL;
    }
    memset(st, 0, sizeof(seqlist_t));
    return st;
}

int is_full_seqlist(seqlist_t *l) {
    return (l->n == MAX) ? 1 : 0;  // if full return 1; else 0
}

void insert_data_seqlist(seqlist_t *l, datatype_t data) {
    if (is_full_seqlist(l)) {
        printf("Insert fail: seqlist is full!\n");
        return;
    }
    l->buf[l->n++] = data;
    return;
}


void printf_data_seqlist(seqlist_t *l) {
    for (int i = 0; i < l->n; i++) {
        printf("No.%d student name: %s, id:%d, age: %d\n",
            i, l->buf[i].name, l->buf[i].id, l->buf[i].age);
    }
    return;
}

int is_empty_seqlist(seqlist_t *l) {
    return (l->n == 0) ? 1 : 0;  // if empty return 1; else 0
}


int delete_data_seqlist(seqlist_t *l, datatype_t data) {
    if (is_empty_seqlist(l)) {
        printf("delete fail: seqlist is empty.\n");
        return -1;
    }
    for (int i = 0; i < l->n; i++) {
        if (l->buf[i].id == data.id) {  // 学生id应具有唯一性
            for (int j = i + 1; j < l->n; j++) {
                l->buf[j - 1] = l->buf[j];
            }
            l->n--;
            return 0;
        }
    }
    printf("delete fail: Student with ID %d not found.\n", data.id);
    return -2;
}


int main()
{
    seqlist_t *l = NULL;
    l = create_empty_seqlist();
    if (l == NULL) return -1;
    datatype_t data;
    printf("please input %d number : ",MAX);
    //满了只取前10个
    while(!is_full_seqlist(l))
    {
        scanf("%s%d%d",&data.name, &data.id, &data.age);        
        insert_data_seqlist(l,data);
    }
    printf_data_seqlist(l);

    printf("===========================================\n");
	scanf("%d",&data.id);

	int ret = delete_data_seqlist(l,data);

	if(ret < 0)
	{
		return -1;
	}

	printf_data_seqlist(l);

    free(l);
    l = NULL;
    return 0;
}
