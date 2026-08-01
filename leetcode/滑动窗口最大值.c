#include "stdlib.h"
#include "stdio.h"
#include "stdbool.h"

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

typedef struct dequeue {
    int *data;
    int front;
    int rear;
    int capacity;
} Dequeue_s;

int front(Dequeue_s *deq) {
    return deq->data[deq->front];
}

bool is_empty(Dequeue_s *deq) {
    return deq->front == deq->rear;
}

void pop(Dequeue_s *deq, int value) {
    while (!is_empty(deq) && front(deq) == value) {
        deq->front++;
    }
}

void push(Dequeue_s *deq, int value) {
    while (!is_empty(deq) && front(deq) <= value) {
        pop(deq, front(deq));
    }
    deq->data[(deq->rear)++] = value;
}


int* maxSlidingWindow(int* nums, int numsSize, int k, int* returnSize) {
    *returnSize = numsSize - k + 1;
    Dequeue_s *deq = (Dequeue_s *)malloc(sizeof(Dequeue_s));
    deq->data = (int *)malloc(sizeof(int) * (numsSize));
    deq->capacity = numsSize;
    deq->front = 0;
    deq->rear = 0;

    int *res = (int *)malloc(sizeof(int) * (*returnSize));
    int res_idx = 0;
    for (int i = 0; i < k; i++) {
        push(deq, nums[i]);
    }
    res[res_idx++] = front(deq);

    for (int i = k; i < numsSize; i++) {
        pop(deq, nums[i - k]);
        push(deq, nums[i]);
        res[res_idx++] = front(deq);
    }

    free(deq->data);
    free(deq);
    return res;
}

int main(void) {
    int nums[6] = {1,3,1,2,0,5};
    int returnSize = 0;
    int *res = maxSlidingWindow(nums, 6, 3, &returnSize);

    for (int i = 0; i < returnSize; i++) {
        printf("%d ", res[i]);
    }
    return 0;
}