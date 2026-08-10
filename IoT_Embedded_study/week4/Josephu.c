#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct person
{
    int number;
    struct person *next;
    /* data */
} Person_t;

Person_t *create_list() {
    Person_t *head = (Person_t *) malloc(sizeof(Person_t));
    head->number = 1;
    head->next = head;
    return head;
}

bool is_empty(Person_t *head) {
    return head->next == head ? true : false;
}

void insert_person(Person_t *head, int data) {
    Person_t *tmp = (Person_t *)malloc(sizeof(Person_t));
    tmp->number = data;
    tmp->next = NULL;

    Person_t *t = head;
    while (t->next != head) {
        t = t->next;
    }
    t->next = tmp;
    tmp->next = head;
    return;
}

void josephu(Person_t *head, int k, int m) {
    Person_t *cur = head;
    for (int i = 1; i < k; i++) {
        cur = cur->next;
    }

    while (!is_empty(cur)) {
        for (int i = 1; i < m - 1; i++) {
            cur = cur->next;
        }
        Person_t *tmp = cur->next;
        cur->next = tmp->next;
        cur = cur->next;
        printf("%d ", tmp->number);
        free(tmp);
    }
    printf("%d\n", cur->number);
    free(cur);
    return;
}

int main() 
{
    int n, m, k;
    scanf("%d%d%d", &n, &k, &m);

    Person_t *head = create_list();
    for (int i = 2; i <= n; i++) {
        insert_person(head, i);
    }

    
    josephu(head, k, m);

    return 0;
}