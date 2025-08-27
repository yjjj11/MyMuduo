#include <iostream>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <sys/fcntl.h>
#include <sys/epoll.h>
#include <netinet/tcp.h>   // TCP_NODELAY需要包含这个头文件。
#include"InetAddress.h"
#include"server_socket.h"
using namespace yazi::socket;
using namespace std;
void usage()
{
    cout<<"USING: ./tcpepoll 127.0.0.1 8080\n";
    return;
}
int main(int argc,char* argv[])
{
    if(argc!=3)
    {
        cout<<"USING: ./tcpepoll 127.0.0.1 8080\n";
        return 0;
    }
    
    InetAddress servaddr(argv[1],atoi(argv[2]));
    ServerSocket server(servaddr);//创建服务器
    int ret,listenfd=server.get_sockfd();
    
    cout<<"listen Succesfull\n";
    int epollfd=epoll_create(1);//创建一个epoll文件描述符

    epoll_event ev,evs[10];
    ev.data.fd=listenfd;
    ev.events=EPOLLIN|EPOLLET;
    epoll_ctl(epollfd,EPOLL_CTL_ADD,listenfd,&ev);

    while(true)
    {
        int num=epoll_wait(epollfd,evs,10,-1);
        if(num<0)
        {
            cout<<"epoll wait() error\n";
            break;
        }else if(num==0)
        {
            cout<<"epoll_Wait() timeout\n";
            continue;
        }
        for(int i=0;i<num;i++)
        {
            int fd=evs[i].data.fd;
            // 对方关闭连接事件
            if (evs[i].events & EPOLLRDHUP) {
                printf("client(eventfd=%d) disconnected.\n", evs[i].data.fd);
                close(evs[i].data.fd);  // 关闭客户端的fd
            } 
            // 可读事件（普通数据/带外数据）
            else if (evs[i].events & (EPOLLIN | EPOLLPRI)) { 
                if (fd == listenfd) {
                    while (true) {
                        // sockaddr_in client_addr;
                        // socklen_t client_len = sizeof(client_addr);
                        
                        // // accept 是非阻塞的！失败会立即返回 -1
                        // int clientfd = accept4(listenfd, (struct sockaddr*)&client_addr, &client_len,SOCK_NONBLOCK);
                        InetAddress clientaddr;
                        int clientfd=server.accept(clientaddr);
                        if (clientfd < 0) {
                            // 情况 1：暂时无新连接（非阻塞 socket 正常行为）
                            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                                break;  // 退出循环，去处理其他事件
                            }
                            // 情况 2：被信号中断（如 Ctrl+C 等），重试 accept
                            else if (errno == EINTR) {
                                continue;
                            }
                            // 情况 3：真错误（如文件描述符耗尽、权限问题等）
                            else {
                                cerr << "accept() error: " << strerror(errno) << endl;
                                // 可选择退出或记录日志，根据需求决定是否崩溃
                                return -1; 
                            }
                        }                 
                        // 能走到这里，说明成功接受了新连接
                        ev.data.fd = clientfd;
                        ev.events = EPOLLIN | EPOLLET | EPOLLRDHUP;  // 边缘触发 + 检测断开
                        epoll_ctl(epollfd, EPOLL_CTL_ADD, clientfd, &ev);
                        
                        printf("accept client(fd=%d,ip=%s,port=%d) ok!\n", clientfd, clientaddr.ip(), clientaddr.port());
                    }
                }else{
                    char buffer[1024];
                    while (true) { 
                        bzero(&buffer, sizeof(buffer));
                        ssize_t nread = read(evs[i].data.fd, buffer, sizeof(buffer));
                        if (nread > 0) {  // 成功读取到数据
                            printf("recv(eventfd=%d):%s\n", evs[i].data.fd, buffer);
                            send(evs[i].data.fd, buffer, strlen(buffer), 0);
                        } 
                        // 读取被信号中断，继续尝试读取
                        else if (nread == -1 && errno == EINTR) { 
                            continue;
                        } 
                        // 非阻塞IO下数据已读完（无数据可读）
                        else if (nread == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) { 
                            break;
                        } 
                        // 客户端连接断开（读返回0）
                        else if (nread == 0) { 
                            printf("client(eventfd=%d) disconnected.\n", evs[i].data.fd);
                            close(fd);
                            // 通常这里也需要 close(evs[i].data.fd) 清理资源，可根据逻辑补充
                            break;
                        }
                    }
                } 
            }
            // 可写事件（暂未实现逻辑）
            else if (evs[i].events & EPOLLOUT) { 
                // 有数据需要写时的逻辑，当前无代码，可扩展发送数据等操作
            }                 // 其他事件（视为错误）
            else { 
                // 其它事件，都视为错误，可补充错误处理（如日志、关闭连接等）
                close(fd);
                cout<<"confd= "<<fd<< "diconnect\n";
            }
        }
    }
}