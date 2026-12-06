#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <error.h>

#define BUF_SIZE 4096

int main(int argc, char *argv[]) {
    int read_fd, write_fd;

    char buffer[BUF_SIZE] = {0};
    int rbytes = 0;
    int wbytes = 0;

    if (argc != 3) {
        fprintf(stderr, "Usage : <%s> <read_file_path> <write_file_path>\n",  argv[0]);
        return -1;
    }

    read_fd = open(argv[1], O_RDONLY); // only read
    write_fd = open(argv[2], O_RDWR|O_CREAT, 0644); // read&write, if file not exist, create it.

    if (read_fd < 0 || write_fd < 0) {
        perror("read()/write() : ");
        return -1;
    }

    rbytes = read(read_fd, buffer, BUF_SIZE);

    while(rbytes > 0) {
        wbytes = write(write_fd, buffer, rbytes);
        if (wbytes < 0) {
            perror("write() : ");
            close(write_fd);
            close(read_fd);
            return -1;
        }
        rbytes = read(read_fd, buffer, BUF_SIZE);
    }
    if (rbytes < 0) {
        perror("read() : ");
        close(write_fd);
        close(read_fd);
        return -1;
    }

    printf("copy %s -> %s success!\n", argv[1], argv[2]);
    close(read_fd);
    close(write_fd);
    return 0;
}