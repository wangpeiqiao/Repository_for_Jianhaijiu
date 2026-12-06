#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/*
    用户从命令行传递参数 ./a.out 127.0.0.1 9090
    利用inet_aton和htons函数把ip,port转换为网络字节序后输出。
    利用inet_ntoa和ntohs函数把ip,port转换为主机字节序后输出。
*/
void ip_convert(const char *ip, const char *port) {
    // 利用inet_aton和htons函数把ip,port转换为网络字节序后输出。
    struct in_addr inp = {0};
    if(inet_aton(ip, &inp) == 0) {
        fprintf(stderr, "fail to inet_aton!\n");
        exit(EXIT_FAILURE);
    }
    printf("netwrok order ip: %#x\n", inp.s_addr);

    uint16_t nport = htons((uint16_t)atoi(port));
    printf("netwrok order port: %#x\n", nport);

    // 利用inet_ntoa和ntohs函数把ip,port转换为主机字节序后输出。
    printf("host order ip: %s\n", inet_ntoa(inp));
    printf("host order port: %d\n", ntohs(nport));
}

int main(int argc, const char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s [ip] [port]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    ip_convert(argv[1], argv[2]);

    return 0;
}