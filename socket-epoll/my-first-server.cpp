//利用poll实现的server模型
#include<iostream>
#include<sys/epoll.h>
#include<csignal>
#include"socket/socket.h"
#include"socket/server_socket.h"
using namespace yazi::socket;
using namespace yazi::utility;
using namespace std;

void set_non_blocking(int confd){
    int flags=fcntl(confd,F_GETFL,0);
	if(flags<0)
	{
		cout<<"socket set_non_blocking failed\n";
        return;
	}
	flags|=O_NONBLOCK;
	if(fcntl(confd,F_SETFL,flags)<0)
	{

		error("socket set_non_blocking failed   error=%d,errmsg=%s",errno,strerror(errno));
		return;
	}
}
void FathEXIT(int sig);//father process signal work func
void ChidEXIT(int sig);//kids process signal work func

int maxfd,listenfd;

int main(int argc,char* argv[])
{
    Logger::instance()->open("./server.log");
    ServerSocket server("127.0.0.1",8080);//全局初始化一个服务器
    listenfd=server.get_sockfd();//获取服务器的fd
    cout<<"listenfd= "<<listenfd<<"\n";

    for(int i=1;i<=64;i++)signal(i,SIG_IGN);//j解决僵尸进程的问题
	signal(SIGTERM,FathEXIT);
	signal(SIGINT,FathEXIT);//SIGTERM 15 SIGINT 2
    
    int epollfd=epoll_create(1);//创建epoll句柄
    epoll_event ev;//声明事件的结构体
    ev.data.fd=listenfd;//指定事件的自定义数据，会随着epoll_wait()返回的事件一并返回。
    ev.events=EPOLLIN;
    //ev.events=EPOLLIN|EPOLLET; //打算让epoll监视读事件
//邦需要监视的socket和事件放入epoll——ctl
    epoll_ctl(epollfd,EPOLL_CTL_ADD,listenfd,&ev);
    epoll_event evs[10];//存放epoll返回的事件

    while(true)//事件循环
    {
        //调用poll（）等待事件的发生（监视哪些socket发生了事件）
        int infds=epoll_wait(epollfd,evs,10,-1);//-1表示不启用超时机制
        //这里的infds就是返回的响应的监听事件的数量
        if(infds<0){
            cout<<"epoll() falied\n";
            break;
        }
        if(infds==0)
        {
            cout<<"epoll() timeout\n";
            continue;
        }

        for(int i=0;i<infds;i++)
        {
          if(evs[i].data.fd==listenfd)//说明是接收新客户端连接请求
          {
            while(true)
            {
                int confd=server.accept();
                //使用于边缘触发的条件下
                if((confd<0)&&(errno==EAGAIN)){cout<<"连接队列为空\n";break;}
                set_non_blocking(confd);
                ev.data.fd=confd;
                ev.events=EPOLLIN;
                //ev.events=EPOLLIN|EPOLLET;   //设置为边缘触发
                epoll_ctl(epollfd,EPOLL_CTL_ADD,confd,&ev);
                cout<<"accept Seccesfull , confd= "<<confd<<"\n";
            }
          }else{//只处理读事件
            char buffer[1024];
            memset(buffer,0,sizeof buffer);
            int readn,fd=evs[i].data.fd;
            char* now=buffer;
            while(true)
            {
                if((readn=recv(fd,now,5,0))<=0)
                {
                    if(readn<0&&errno==EAGAIN)
                    {//数据读完了，接收缓冲区为空
                        send(fd,buffer,strlen(buffer),0);
                        cout<<"recv(fd= "<<fd<<")  buffer="<<buffer<<"\n";
                    }else{//连接关闭了
                        close(fd);
                        cout<<"recv(confd="<<fd<<") disconnect\n";
                    }
                    break;
                }else now+=readn; //缓冲区头位置后移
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
    signal(SIGTERM,SIG_IGN);
    signal(SIGINT,SIG_IGN);
    // 关闭所有客户端连接
    // for (int fd = 0; fd <= maxfd; ++fd) {
    //     if (fd != listenfd && fds[fd].fd!=-1) {
    //         close(fd);
    //     }
    // }
    exit(0);
}
