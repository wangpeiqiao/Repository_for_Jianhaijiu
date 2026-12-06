#include "udp.h"

#include <unistd.h>
#include <sys/types.h>          /* See NOTES */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void send_messages(int sockfd, struct sockaddr_in *dest_addr, socklen_t len) {
    char buf[1024] = {0};

    while(1) {
        memset(buf, 0, 1024);
        puts("> ");
        fgets(buf, 1023, stdin);
        buf[strlen(buf) - 1] = '\0';

        int n = sendto(sockfd, buf, strlen(buf), 0, (const struct sockaddr *)dest_addr, len);
        if (n < 0) {
            perror("Fail to sendto");
            close(sockfd);
            exit(EXIT_FAILURE);
        }

        if (strcmp(buf, "quit") == 0) {
            break;
        }
    }

    return;
}

int main(int argc, const char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s [ip] [port]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in dest_addr = {0};
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons((uint16_t)atoi(argv[2]));
    if (inet_aton(argv[1], &dest_addr.sin_addr) == 0) {
        close(sockfd);
        fprintf(stderr, "fail to inet_aton\n");
        exit(EXIT_FAILURE);
    }

    send_messages(sockfd, &dest_addr, sizeof(dest_addr));
    close(sockfd);

    return 0;
}