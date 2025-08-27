#pragma once
#include"Socket.h"
#include"Channel.h"
#include"EventLoop.h"
#include"Acceptor.h"
#include"Connection.h"
#include<map>
#include"ThreadPoll.h"
using namespace std;
class TcpServer
{
private:
    Acceptor *acceptor_;    //一个tcpserver只有一个acceptor
    EventLoop *mainloop_;        //多线程情况下一个TcpServer类可以有多个事件循环
    std::map<int,Connection*>conmp;
    vector<EventLoop*> subloops_;
    ThreadPool *threadpool_;    //线程池
    int threadnum_;     //线程池的大小就是从事件循环的大小
    
    std::function<void(Connection*)> newconnectioncb_;    // 回调EchoServer::HandleNewConnection()。
    std::function<void(Connection*)> closeconnectioncb_;  // 回调EchoServer::HandleClose()。
    std::function<void(Connection*)> errorconnectioncb_;  // 回调EchoServer::HandleError()。
    std::function<void(Connection*, std::string & message)> onmessagecb_;  // 回调EchoServer::HandleMessage()。
    std::function<void(Connection*)> sendcompletecb_;     // 回调EchoServer::HandleSendComplete()。
    std::function<void(EventLoop*)> timeoutcb_;           // 回调EchoServer::HandleTimeOut()。

public:
    TcpServer(const std::string &ip , const uint16_t port,int threadnum=3);
    ~TcpServer();

    void start();
    
    void newconnection(Socket* clientsock);
    void closeconnection(Connection *conn); // 关闭客户端的连接，在Connection类中回调此函数。
    void errorconnection(Connection *conn); // 客户端的连接错误，在Connection类中回调此函数。
    void onmessage(Connection* conn,std::string& message);
    void sendcomplete(Connection* conn);
    void epolltimeout(EventLoop* loop);

    void setnewconnectioncb(std::function<void(Connection*)> fn);
    void setcloseconnectioncb(std::function<void(Connection*)> fn);
    void seterrorconnectioncb(std::function<void(Connection*)> fn);
    void setonmessagecb(std::function<void(Connection*, std::string &message)> fn);
    void setsendcompletecb(std::function<void(Connection*)> fn);
    void settimeoutcb(std::function<void(EventLoop*)> fn);
};