#include "stdio.h"
#include "stdlib.h"
#include "./uthash.h"
#include "string.h"

struct fruit_hash {
    int key;  // 水果种类
    int value;  // 水果数量
    UT_hash_handle hh;
};

struct fruit_hash *fruit_list = NULL;

int get_count(void) {
    return HASH_COUNT(fruit_list);
}

struct fruit_hash *find_fruit(int fruit) {
    struct fruit_hash *tmp = NULL;
    HASH_FIND_INT(fruit_list, &fruit, tmp);
    return tmp;
}

void add_fruit(int fruit) {
    struct fruit_hash *tmp = find_fruit(fruit);
    if (tmp == NULL) {
        tmp = (struct fruit_hash *)malloc(sizeof(struct fruit_hash));
        tmp->key = fruit;
        tmp->value = 0;
        HASH_ADD_INT(fruit_list, key, tmp);
    }
    tmp->value++;
}

void delete_fruit(int fruit) {
    struct fruit_hash *tmp = find_fruit(fruit);
    if (tmp == NULL) return;
    tmp->value--;
    if (tmp->value == 0) {
        HASH_DEL(fruit_list, tmp);
        free(tmp);
    }
}


int totalFruit(int* fruits, int fruitsSize) {
    int slow = 0;
    int fast = 0;
    int res = 0;
    int cur_len = 0;
    for (;fast < fruitsSize; fast++) {
        add_fruit(fruits[fast]);
        cur_len++;
        while(get_count() > 2) {
            delete_fruit(fruits[slow++]);
            cur_len--;
        }
        res = cur_len > res ? cur_len : res;
    }
    return res;
}

int main() {
    int fruits[] = {1, 2, 3, 2, 2};
    int res = totalFruit(fruits, 5);
    printf("%d\n", res);

    // int nums[] = {-4,-1,0,3,10};
    // int *res = NULL;
    // int ret_size = 0;
    // res = sortedSquares(nums, 5, &ret_size);
    // for (int i = 0; i < ret_size; i++) {
    //     printf("%d\n", res[i]);
    // }
    // free(res);
    return 0;
}