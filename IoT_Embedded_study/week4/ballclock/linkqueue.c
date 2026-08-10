#include "head.h"

//链式队列的操作
linkqueue_t *create_empty_linkqueue() {
    linkqueue_t *queue = (linkqueue_t *)malloc(sizeof(linkqueue_t));
    if (queue == NULL) {
        printf("create linkqueue malloc fail!\n");
        return NULL;
    }
    linknode_t *head = (linknode_t *)malloc(sizeof(linknode_t));
    if (head == NULL) {
        printf("create linkqueue head node malloc fail!\n");
        free(queue);
        queue = NULL;
        return NULL;
    }
    head->next = NULL;
    queue->front = head;
    queue->rear = head;
    return queue;
}

int is_empty_linkqueue(linkqueue_t *q) {
    return q->front == q->rear;
}

int enter_linkqueue(linkqueue_t *q, data_t data) {
    linknode_t *temp = (linknode_t *)malloc(sizeof(linknode_t));
    if (temp == NULL) {
        printf("enter linkqueue malloc fail!\n");
        return -1;
    }
    temp->data = data;
    temp->next = q->rear->next;
    q->rear->next = temp;
    q->rear = temp;
    return 0;
}

data_t delete_linkqueue(linkqueue_t *q) {
    linknode_t *temp = q->front->next;
    q->front->next = temp->next;
    data_t ret = temp->data;
    free(temp);
    temp = NULL;
    if (q->front->next == NULL) {
        q->rear = q->front;
    }
    return ret;
}

