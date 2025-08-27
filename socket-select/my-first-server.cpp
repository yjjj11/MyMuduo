#include<iostream>
#include<sys/select.h>
#include<csignal>
#include"socket/socket.h"
#include"socket/server_socket.h"
using namespace yazi::socket;
using namespace yazi::utility;
using namespace std;

void FathEXIT(int sig);//father process signal work func
void ChidEXIT(int sig);//kids process signal work func

int maxfd,listenfd;
fd_set readfds;     //需要监听事件的socket的集合bitmap

int main(int argc,char* argv[])
{
    Logger::instance()->open("./server.log");
    ServerSocket server("127.0.0.1",8080);//全局初始化一个服务器
    listenfd=server.get_sockfd();//获取服务器的fd

    for(int i=1;i<=64;i++)signal(i,SIG_IGN);//j解决僵尸进程的问题
	signal(SIGTERM,FathEXIT);
	signal(SIGINT,FathEXIT);//SIGTERM 15 SIGINT 2
    
    
    FD_ZERO(&readfds);  //全部清零
    FD_SET(listenfd,&readfds);    //设置服务器的
    maxfd = listenfd; //位图中的最大sockfd

    // int bb=0;
    //第一次连接时休眠并进入下一循环，也会在下一个循环处理连接，不会iushi

    while(1)
    {
        //用于表示超时时间的结沟体
        struct timeval timeout;
        timeout.tv_sec=10;//秒
        timeout.tv_usec=0; //微秒

        fd_set tmpfds=readfds;//selcet函数中会修改位图，因此要先复制一份传入
        // fd_set tmpfds1=readfds;
        int infds=select(maxfd+1,&tmpfds,NULL,NULL,0);
        //最大位图，监视位图，写入位图，异常位图，超时时间
        
        if(infds<0)//表示调用select失败
        {
            cout<<"select() falied\n";
            break;
        }
        if(infds==0)
        {
            cout<<"select() timeout\n";
        }

        //如果发送缓冲区没有被写满，就可以一直输出这一行，一直触发写事件
        // for(int wfd=0;wfd<=maxfd;wfd++)
        // {
        //     if(FD_ISSET(wfd,&tmpfds1)==0)continue;
        //     cout<<"confd="<<wfd<<"触发了写事件\n";
        // }


        for(int i=0;i<=maxfd;i++)
        {
            if(FD_ISSET(i,&tmpfds)==0)continue;

            if(listenfd==i)//如果是服务器有事件，那一定是有新的客户端connect上来了
            {
                int confd=server.accept();
                if(confd==-1)
                {
                    cout<<"accept() faild\n";
                    continue;
                }
                cout<<"accept Succesfull,client(sockfd="<<confd<<")\n";
                FD_SET(confd,&readfds);
                if(confd>maxfd)maxfd=confd;
            }
            else{//否则就是连接的客户端有事件，要么是发来了数据，要么是断开了连接
                char buffer[1024]={0};
                memset(buffer,0,sizeof(buffer));
                int n=0;
                if((n=recv(i,buffer,sizeof(buffer),0))<=0)
                {
                    //如果buffer比较小，装不下，select会分多次填充
                    cout<<"client(confd="<<i<<") 已经断开连接\n";
                    close(i);//关闭连接
                    FD_CLR(i,&readfds);//清除位图中的当前客户端文件描述符

                    if(i==maxfd)//更新最大的maxfd
                    {
                        for(int j=maxfd-1;j>=0;j--)
                        {
                            if(FD_ISSET(j,&readfds))
                            {
                                maxfd=j;
                                break;
                            }
                        }
                     }
                }
                else{
                    //如果客户端有报文发过来
                    printf("recv(confd=%d):%s\n",i,buffer);
                    send(i,buffer,n,0);
                    //把接收到的保温内容原封不动的发回去
                }
            }
        }

        
    }
    //7.关闭socket（实际上while(1)永远不会执行到这里）
    for (int fd = 0; fd <= maxfd; ++fd) {
    if (fd != listenfd && FD_ISSET(fd, &readfds)) {
        close(fd);
    }
    }
    server.close();
    debug("客户端已关闭");
    return 0;
}
    
void FathEXIT(int sig) {
    // 关闭所有客户端连接
    for (int fd = 0; fd <= maxfd; ++fd) {
        if (fd != listenfd && FD_ISSET(fd, &readfds)) {
            close(fd);
        }
    }
    exit(0);
}
