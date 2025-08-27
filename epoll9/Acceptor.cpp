#include"Acceptor.h"

// 构造函数初始化（列表初始化 loop_ 成员）
Acceptor::Acceptor(EventLoop *loop, const std::string &ip, const uint16_t port)
    : loop_(loop) {
    // 2. 初始化服务端地址（IP + 端口）
    InetAddress servaddr(ip, port);                     
    servsock_=new ServerSocket(servaddr);
    acceptchannel_ = new Channel(loop_->ep(), servsock_->fd()); 
    // 7. 设置读回调（绑定 newconnection 函数，传递 servchannel、servsock 上下文）
    acceptchannel_->setreadcallback(
    std::bind(&Channel::newconnection, acceptchannel_, servsock_)); 
    // 8. 启用读事件监听（让 epoll_wait 关注该 Channel 的读事件）
    acceptchannel_->enablereading();                       
}

Acceptor::~Acceptor() 
{
    delete servsock_;
    delete acceptchannel_;
}