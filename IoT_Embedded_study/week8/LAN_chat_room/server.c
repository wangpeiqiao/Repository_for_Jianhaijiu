#include "server.h"

client_info_t *create_client_info_linklist() {
    client_info_t *head = (client_info_t *)malloc(sizeof(client_info_t));
    if (head == NULL) {
        fprintf(stderr, "create link_list: malloc failed!\n");
        exit(EXIT_FAILURE);
    }
    memset(head, 0, sizeof(head));
    head->next = NULL;
    return head;
}

//遍历链表，把消息发送给每一个客户端
int find_linklist(client_info_t *head, datatype_t data)
{
    client_info_t *p;

    for(p = head->next; p != NULL;  p = p->next)
    {
        //结构体类型数据不能直接比较
        //if(p->data == data)
        //        return 1;
        
        if(memcmp(&(p->data), &data, sizeof(datatype_t)) == 0)
                return 1;

    }

    return 0;
}

void insert_data_linklist(client_info_t *head, datatype_t data) {
    if (find_linklist(head, data)) {
        return;
    }

    client_info_t *new_user = (client_info_t *)malloc(sizeof(client_info_t));
    new_user->data = data;
    new_user->next = head->next;
    head->next = new_user;

    return;
}

void broadcast_message(int sockfd, const char *data, ssize_t data_len, client_info_t *head) {
    client_info_t *p = head;
    while ((p = p->next) != NULL) {
        sendto(sockfd, data, data_len, 0, (const struct sockaddr *)&p->data, sizeof(p->data));
    }
    return;
}

void main_process(int sockfd, client_info_t *head) {
    char recv_data[1024];

    while(true) {
        memset(recv_data, 0, sizeof(recv_data));

        datatype_t peer_addr = {0};
        socklen_t addr_len = sizeof(peer_addr);

        //服务端收到消息
        int n = recvfrom(sockfd, recv_data, sizeof(recv_data), 0, (struct sockaddr *)&peer_addr, &addr_len);
        if (n < 0) {
            perror("recvfrom failed!");
            exit(EXIT_FAILURE);
        }

        //判断该地址及端口是否在链表中已经存放了，不存在则把该地址
        //填充到链表中去
        insert_data_linklist(head, peer_addr);

        broadcast_message(sockfd, recv_data, n, head);
    }
}


int main(int argc, char *argv[]) {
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

    client_info_t *head = create_client_info_linklist();

    main_process(sockfd, head);;

    close(sockfd);

    return 0;
}