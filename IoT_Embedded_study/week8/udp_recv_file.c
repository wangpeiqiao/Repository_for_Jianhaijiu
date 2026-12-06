#include "udp.h"

#include <unistd.h>
#include <sys/types.h>          /* See NOTES */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define RECV_FILE "./new_data.txt"

void recv_message(int sockfd) {
    char buf[2048] = {0};
    FILE *file_fd = fopen(RECV_FILE, "w+");

    while(1) {
        struct sockaddr_in src_addr = {0};
        socklen_t len = sizeof(src_addr);
        memset(buf, 0, sizeof(buf));

        ssize_t n = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *)&src_addr, &len);
        if (n < 0) {
            perror("Fail to recv");
            close(sockfd);
            exit(EXIT_FAILURE);
        }

        if (strcmp(buf, END_MESS) == 0) {
            break;
        }

        fputs(buf, file_fd);
    }
    fclose(file_fd);
    return;
}

int main(int argc, const char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s [ip] [port]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "failed to socket!\n");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in local_addr = {0};
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons((uint16_t)atoi(argv[2]));
    if (inet_aton(argv[1], &local_addr.sin_addr) == 0) {
        close(sockfd);
        fprintf(stderr, "fail to inet_aton\n");
        exit(EXIT_FAILURE);
    }

    if (bind(sockfd, (struct sockaddr *)&local_addr, sizeof(local_addr)) < 0) {
        perror("failed to bind");
        exit(EXIT_FAILURE);
    }

    recv_message(sockfd);
    close(sockfd);

    return 0;
}