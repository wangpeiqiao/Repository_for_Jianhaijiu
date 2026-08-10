#include "head.h"

static linkqueue_t *ball_queue = NULL;
static linkstack_t *minutes_stack = NULL;
static linkstack_t *five_mimutes_stack = NULL;
static linkstack_t *hour_stack = NULL;

void init_process() {
    ball_queue = create_empty_linkqueue();

    for (int i = 1; i <= N; i++) {
        enter_linkqueue(ball_queue, i);
    }

    minutes_stack = create_empty_linkstack();
    five_mimutes_stack = create_empty_linkstack();
    hour_stack = create_empty_linkstack();
    return;
}

int is_orgin_queue() {
    linknode_t *tmp = ball_queue->front->next;
    int i = 1;
    while(tmp != NULL) {
        if (tmp->data != i) {
            return 0;
        }
        i++;
        tmp = tmp->next;
    }
    return (i == N + 1);
}

int ball_clock() {
    int time = 0;
    while (1)
    {
        data_t ball = delete_linkqueue(ball_queue);
        if (minutes_stack->n == 4) {  // 分钟指示器满，出栈
            for (int i = 0; i < 4; i++) {
                data_t tmp = pop_linkstack(minutes_stack);
                enter_linkqueue(ball_queue, tmp);
            }
            
            if (five_mimutes_stack->n == 11) {  // 5分钟指示器满，出栈
                for (int i = 0; i < 11; i++) {
                    data_t tmp = pop_linkstack(five_mimutes_stack);
                    enter_linkqueue(ball_queue, tmp);
                }
                
                if(hour_stack->n == 11) {  // 小时指示器满
                    for (int i = 0; i < 11; i++) {
                        data_t tmp = pop_linkstack(hour_stack);
                        enter_linkqueue(ball_queue, tmp);
                    }
                    enter_linkqueue(ball_queue, ball);

                    // 所有小球再次回到ball_queue，耗时12小时，判断顺序是否等于初始队列
                    time += 12;
                    if (is_orgin_queue()) {
                        return time;
                    }
                } else {
                    push_linkstack(hour_stack, ball);
                }
            } else {  // 入栈5分钟指示器
                push_linkstack(five_mimutes_stack, ball);
            }

        } else {  // 入栈分钟指示器
            push_linkstack(minutes_stack, ball);
        }

    }
    return 0;
}

int main() {
    // 1、init 
    init_process();
    int time = ball_clock();
    printf("cost %d days.\n", time / 24);
    return 0;
}