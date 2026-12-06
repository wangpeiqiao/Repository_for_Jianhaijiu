#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <unistd.h>
#include <pthread.h>
#include <sys/types.h>         /* See NOTES */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void *recv_message(void *arg)
{
    int sockfd = *(int *)arg;

    int n = 0;
    char buf[1024] = {0};
    struct sockaddr_in client_addr;
    int len = sizeof(client_addr);

    while(1)
    {
        memset(buf,0,sizeof(buf));
        //接收服务器转发的消息
        n = recvfrom(sockfd,buf,sizeof(buf),0,(struct sockaddr *)&client_addr,&len);
        if(n < 0)
        {
            perror("Fail to recvfrom"); 
            exit(EXIT_FAILURE);
        }

        if(strncmp(buf,"quit",4) == 0)
            break;

        printf("recv %d bytes : %s\n",n,buf);
    }

    exit(EXIT_SUCCESS);
}

void send_data(int sockfd,struct sockaddr_in *addr,int len)
{
    int n = 0;
    char buf[1024] = {0};

    while(1)
    {
        putchar('>');   
        memset(buf,0,sizeof(buf));
        fgets(buf,sizeof(buf),stdin);
        buf[strlen(buf) - 1] = '\0'; //'\n'--->'\0'

        if(strncmp(buf,"quit",4) == 0)
            break;

        n = sendto(sockfd,buf,strlen(buf),0,(struct sockaddr *)addr,len);
        if(n < 0)
        {
            perror("Fail to sendto");   
            exit(EXIT_FAILURE);
        }
    }
    return ;
}

//./a.out ip port
int main(int argc, const char *argv[])
{
    int sockfd;
    struct sockaddr_in peer_addr;
    int len = sizeof(peer_addr);
    int ret = 0;
    pthread_t tid;
    if(argc != 3)
    { 
        fprintf(stderr,"Usage : %s ip port!\n",argv[0]);
        exit(EXIT_FAILURE);
    }

    //1.通过socket创建文件描述符
    sockfd = socket(AF_INET,SOCK_DGRAM,0);
    if(sockfd < 0)
    {
        perror("Fail to socket!");  
        return -1;
    }

    //2.填充服务器的ip + port
    memset(&peer_addr,0,sizeof(peer_addr));
    peer_addr.sin_family = AF_INET;
    peer_addr.sin_port = htons(atoi(argv[2]));
    peer_addr.sin_addr.s_addr = inet_addr(argv[1]);

    //3.创建接收线程，接收数据
    ret = pthread_create(&tid,NULL,recv_message,(void *)&sockfd); 
    if(ret != 0)    
    {
        fprintf(stderr,"Fail to pthread_create : %s\n",strerror(ret));
        exit(EXIT_FAILURE);
    }

    //3.发送数据
    send_data(sockfd,&peer_addr,len);

    //4.关闭文件描述符
    close(sockfd);
    return 0;
}
