#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

#define MSG_PATHNAME "./msgqueue_test"
#define PROJECT_ID 100

#define MSG_TYPE0 100
#define MSG_TYPE1 200
#define MSG_LEN 128

struct msgbuf {
    long mtype;
    char mtext[MSG_LEN];
};

int main() {
    key_t key;
    int msgid;
    int ret;
    pid_t pid;

    // create msg queue
    key = ftok(MSG_PATHNAME, PROJECT_ID);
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

    // create child process
    pid = fork();
    if (pid == -1) {
        perror("[ERROR] fork() ");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        struct msgbuf rcvbuf;
        ssize_t rbytes = msgrcv(msgid, (void *)&rcvbuf, MSG_LEN, MSG_TYPE0, 0);
        if (rbytes < 0) {
            perror("[ERROR] msgrcv() ");
            exit(EXIT_FAILURE);
        }
        printf("pid: <%d> rcv msg type: <%d> : %s\n", getpid(), MSG_TYPE0, rcvbuf.mtext);
    } else {
        pid = fork();
        if (pid == -1) {
            perror("[ERROR] fork() ");
            exit(EXIT_FAILURE);
        }
        if (pid == 0) {
            struct msgbuf rcvbuf;
            ssize_t rbytes = msgrcv(msgid, (void *)&rcvbuf, MSG_LEN, MSG_TYPE1, 0);
            if (rbytes < 0) {
                perror("[ERROR] msgrcv() ");
                exit(EXIT_FAILURE);
            }
            printf("pid: <%d> rcv msg type: <%d> : %s\n", getpid(), MSG_TYPE1, rcvbuf.mtext);
        } else {
            struct msgbuf msg;
            printf("please input: ");
            scanf("%127s", msg.mtext);
            int ret;

            msg.mtype = MSG_TYPE0;
            ret = msgsnd(msgid, (void *)&msg, strlen(msg.mtext) + 1, 0);
            if (ret < 0) {
                perror("[ERROR] msgsnd1()");
                exit(EXIT_FAILURE);
            }
            printf("pid: <%d> send msg1\n", getpid());

            msg.mtype = MSG_TYPE1;
            ret = msgsnd(msgid, (void *)&msg, strlen(msg.mtext) + 1, 0);
            if (ret < 0) {
                perror("[ERROR] msgsnd2()");
                exit(EXIT_FAILURE);
            }
            printf("pid: <%d> send msg2\n", getpid());

            ret = msgctl(msgid, IPC_RMID, NULL);
            if (ret == -1) {
                perror("[ERROR] msgctl() ");
                exit(EXIT_FAILURE);
            }
        }
    }






    return 0;
}