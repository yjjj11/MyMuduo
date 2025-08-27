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
#include"EventLoop.h"
#include"TcpServer.h"
using namespace yazi::socket;
using namespace std;
int main(int argc,char* argv[])
{
    if(argc!=3)
    {
        cout<<"USING: ./tcpepoll 127.0.0.1 8080\n";
        return 0;
    }
    
    TcpServer tcpserver(argv[1],atoi(argv[2]));
    tcpserver.start();
}