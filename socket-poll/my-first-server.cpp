//利用poll实现的server模型
#include<iostream>
#include<sys/poll.h>
#include<csignal>
#include"socket/socket.h"
#include"socket/server_socket.h"
using namespace yazi::socket;
using namespace yazi::utility;
using namespace std;

void FathEXIT(int sig);//father process signal work func
void ChidEXIT(int sig);//kids process signal work func

int maxfd,listenfd;
pollfd fds[1024];//fds存放需要监视的socket
int main(int argc,char* argv[])
{
    Logger::instance()->open("./server.log");
    ServerSocket server("127.0.0.1",8080);//全局初始化一个服务器
    listenfd=server.get_sockfd();//获取服务器的fd
    cout<<"listenfd= "<<listenfd<<"\n";

    for(int i=1;i<=64;i++)signal(i,SIG_IGN);//j解决僵尸进程的问题
	signal(SIGTERM,FathEXIT);
	signal(SIGINT,FathEXIT);//SIGTERM 15 SIGINT 2
    
    
    for(int i=0;i<1024;i++)fds[i].fd=-1;
    
    //让poll监视我们的listenfd
    fds[listenfd].fd=listenfd;
    fds[listenfd].events=POLLIN;
    
    maxfd=listenfd;

    while(true)
    {
        //调用poll（）等待事件的发生（监视哪些socket发生了事件）
        int infds=poll(fds,maxfd+1,100000);

        if(infds<0)//表示调用select失败
        {
            cout<<"poll() falied\n";
            break;
        }
        if(infds==0)
        {
            cout<<"poll() timeout\n";
            continue;
        }

        for(int fd=0;fd<=maxfd;fd++)
        {
            if(fds[fd].fd<0)continue;
            //如果没有读事件也continue
            if(fds[fd].revents&POLLIN==0)continue;

            if(fd==listenfd)//说明是server'监听事件，那就是有新的客户端要连进来
            {
                int confd=server.accept();
                if(confd<0){cout<<"accept() failed\n";continue;}
                //修改我们的轮询数组
                fds[confd].fd=confd;
                fds[confd].events=POLLIN;
                if(maxfd<confd)maxfd=confd;
            }else{//客户端有新监听事件，报文提交或断开连接
                char buffer[1024];
                memset(buffer,0,sizeof buffer);
                int len=0;
                if((len=recv(fd,buffer,sizeof(buffer),0))<=0)
                {
                    //说明连接关闭了
                    close(fd);
                    cout<<"对方客户端以关闭\n";
                    fds[fd].fd=-1;

                    if(fd==maxfd)
                    {
                        for(int i=maxfd-1;i>=0;i--)
                        {
                            if(fds[fd].fd!=-1)
                            {
                                maxfd=i;
                                break;
                            }
                        }
                    }
                }else{
                    cout<<"recv(confd= "<<fd<<"}:"<<buffer<<"\n";
                    send(fd,buffer,len,0);
                }
            }
        }

        

        
    }
    //7.关闭socket（实际上while(1)永远不会执行到这里）

    server.close();
    debug("客户端已关闭");
    return 0;
}
    
void FathEXIT(int sig) {
    // 关闭所有客户端连接
    for (int fd = 0; fd <= maxfd; ++fd) {
        if (fd != listenfd && fds[fd].fd!=-1) {
            close(fd);
        }
    }
    exit(0);
}
