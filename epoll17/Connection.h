#pragma once
#include <functional>
#include "Socket.h"
#include "InetAddress.h"
#include "Channel.h"
#include "EventLoop.h"
#include"Buffer.h"
class Connection
{
private:
    EventLoop *loop_;       // Connection对应的事件循环，在构造函数中传入。
    Socket *clientsock_;    // 与客户端通讯的Socket。
    Channel *clientchannel_;// Connection对应的channel，在构造函数中创建。
    Buffer inputbuffer_;
    Buffer outputbuffer_;   //接收和发送缓冲区
    
    
    std::function<void(Connection*)> closecallback_;
    std::function<void(Connection*)> errorcallback_;
    std::function<void(Connection*,std::string&)> onmessagecallback_;
    std::function<void(Connection*)> sendcompletecallback_;   //发送数据时的回调函数
public:
    Connection(EventLoop *ep, Socket *clientsock);
    ~Connection();

    string ip()const {return clientsock_->ip();}
	uint16_t port()const{return clientsock_->port();}
	int fd()const{return clientsock_->fd();}
    void onmessage();
    void closecallback();           //这是客户端在主动断开连接的时候channel类回调的函数
    void errorcallback();           //这是客户端在连接错误的时候channel类回调的函数
    void writecallback();
    void setclosecallback(std::function<void(Connection*)> fn);           //这是客户端在主动断开连接的时候channel类回调的函数
    void seterrorcallback(std::function<void(Connection*)> fn);           //这是客户端在连接错误的时候channel类回调的函数
    void setonmessagecallback(std::function<void(Connection*,std::string&)> fn); 
    void setsendcompletecallback(std::function<void(Connection*)> fn); 

    void send(const char* data,size_t size);

};