#pragma once
#include"Socket.h"
#include"Channel.h"
#include"EventLoop.h"
#include"Acceptor.h"
#include"Connection.h"
#include<map>
using namespace std;
class TcpServer
{
private:
    Acceptor *acceptor_;    //一个tcpserver只有一个acceptor
    EventLoop loop_;        //多线程情况下一个TcpServer类可以有多个事件循环
    std::map<int,Connection*>conmp;
public:
    TcpServer(const std::string &ip , const uint16_t port);
    ~TcpServer();

    void start();
    void newconnection(Socket* clientsock);
};