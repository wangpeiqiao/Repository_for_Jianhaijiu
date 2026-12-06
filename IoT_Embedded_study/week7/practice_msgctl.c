#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_PATHNAME "./msgqueue_test"
#define PROJECT_ID 100

int main() {
    key_t key = ftok(MSG_PATHNAME, PROJECT_ID);
    int msgid;
    int ret;

    if (key == -1) {
        perror("[ERROR] ftok() ");
        exit(EXIT_FAILURE);
    }

    msgid = msgget(key, IPC_CREAT | 0644);
    if (msgid == -1) {
        perror("[ERROR] msgget() ");
        exit(EXIT_FAILURE);
    }

    printf("msgqueue_id: %d\n", msgid);

    ret = msgctl(msgid, IPC_RMID, NULL);
    if (ret == -1) {
        perror("[ERROR] msgctl() ");
        exit(EXIT_FAILURE);
    }

    return 0;
}