#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int global = 0;

int main(void) {
    pid_t p = fork();

    if (p == 0) {
        // 子进程
        global = 100;
        printf("pid: <%d> , global = %d\n", getpid(), global);
    } else if (p > 0) {
        printf("pid: <%d> , global = %d\n", getpid(), global);
    } else {
        perror("[ERROR] fork() :");
        exit(EXIT_FAILURE);
    }
    return 0;
}