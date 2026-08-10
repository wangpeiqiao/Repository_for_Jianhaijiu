#include "head.h"

/* 
链式栈的操作 
*/

linkstack_t *create_empty_linkstack() {
    linkstack_t *stack = (linkstack_t *)malloc(sizeof(linkstack_t));
    if (stack == NULL) {
        printf("create_linkstack malloc fail.\n");
        return NULL;
    }
    stack->top = NULL;
    stack->n = 0;
    return stack;
}

int is_empty_linkstack(linkstack_t *s) {
    return s->n == 0 ? 1 : 0;
}

int push_linkstack(linkstack_t *s, data_t data){
    linknode_t *node = malloc(sizeof(linknode_t));
    if (node == NULL) {
        printf("push stack malloc node fail!\n");
        return -1;
    }
    node->data = data;
    node->next = s->top;
    s->top = node;
    s->n++;
    return 0;
}

data_t pop_linkstack(linkstack_t *s) {
    linknode_t *temp = s->top;
    data_t ret = temp->data;
    s->top = s->top->next;
    s->n--;
    free(temp);
    temp = NULL;
    return ret;
}

data_t get_top_data(linkstack_t *s) {
    return s->top->data;
}

