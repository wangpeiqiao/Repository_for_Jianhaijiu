#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 128

int main(void) {
    int pipefd[2];
    int ret = pipe(pipefd);
    if (ret < 0) {
        perror("[ERROR] pipe() : ");
        exit(EXIT_FAILURE);
    }

    pid_t p = fork();
    if (p < 0) {
        perror("[ERROR] fork() :");
        exit(EXIT_FAILURE);
    }

    // 创建一个子进程，负责循环从管道中读取数据,父进程从键盘读取数据后,写入到管道中，输入 “quit” 字符串时退出
    if (p == 0) {
        // 子进程
        close(pipefd[1]); // close write fd
        while(1) {
            char buffer[BUFFER_SIZE] = {0};
            ssize_t rbytes = read(pipefd[0], (void *)buffer, BUFFER_SIZE);
            if (rbytes == 0) {  // 当管道的写端被关闭了，从管道中读取剩余数据后，read 函数返回 0
                break;
            }
            if (rbytes == -1) {
                perror("[ERROR] read() : ");
                break;
            }
            if (strcmp(buffer, "quit") == 0) {
                break;
            }
            printf("buffer: %s\n", buffer);
        }
        close(pipefd[0]);
        exit(EXIT_FAILURE);
    } else if (p > 0) {
        close(pipefd[0]); // close read fd
        char buffer[BUFFER_SIZE] = {0};
        while(scanf("%127s", buffer) != EOF) {
            ssize_t wbytes = write(pipefd[1], buffer, strlen(buffer) + 1);
            if (wbytes == -1) {
                perror("[ERROR] write() : ");
                close(pipefd[1]);
                wait(NULL);
                exit(EXIT_FAILURE);
            }

            if (strcmp(buffer, "quit") == 0) {
                break;
            }
        }
        close(pipefd[1]);
        wait(NULL);
    }
    return 0;
}