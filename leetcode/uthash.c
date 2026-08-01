#include "../uthash.h"


typedef struct my_hash {
    int key;
    int value;
    UT_hash_handle hh;
} hash_s;

hash_s *hashs = NULL;

// 查
hash_s *hash_find(int key) {
    hash_s *entry = NULL;
    HASH_FIND_INT(hashs, &key, entry); // 一定要传递地址
    return entry;
}

//增 & 改
void hash_add(int key, int value) {
    hash_s *entry = hash_find(key); /*重复性检查，当把两个相同key值的结构体添加到哈希表中时会报错*/
    if (entry == NULL) {
        entry = (hash_s *)malloc(sizeof(hash_s));
        entry->key = key;
        HASH_ADD_INT(hashs, key, entry);   /* key: name of key field */
    }
    entry->value = value;
    return;
}

//删
hash_s *hash_delete(int key) {
    hash_s *entry = hash_find(key);
    if (entry != NULL) {
        HASH_DEL(hashs, entry);
    }
    return entry;
}

// 获取哈希表元素个数
int hash_count(void) {
    return HASH_COUNT(hashs);
}

// 遍历删除所有元素
void hash_delete_all(void) {
    hash_s *cur_entry, *tmp;
    HASH_ITER(hh, hashs, cur_entry, tmp) {
        HASH_DEL(hashs, cur_entry);
        free(cur_entry);
    }
}
