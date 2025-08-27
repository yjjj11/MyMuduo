#include <iostream>
#include <unistd.h>
#include<vector>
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
#include"Epoll.h"
#include"Channel.h"
using namespace yazi::socket;
using namespace std;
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

    Epoll ep;
    Channel* servchannel=new Channel(&ep,listenfd);//先把句柄添加到红黑树里
    servchannel->enablereading();//再打开监听读模式
    servchannel->setreadcallback(std::bind(&Channel::newconnection,servchannel,&server));
    vector<Channel*>channels; //存放epoll_wait()的监听事件

    while(true)
    {
        channels=ep.loop(); //等待监听的fd有事件发生

        for(auto &ch:channels)
        {
            ch->handleevent();
        }
    }
}