#include"Connection.h"

Connection::Connection(Epoll *ep, Socket *clientsock):clientsock_(clientsock),ep_(ep)
{
    clientchannel_ = new Channel(ep_, clientsock->fd());
    clientchannel_->enablereading();  // 注册读事件
    clientchannel_->useet();          // 使用边缘触发模式
    clientchannel_->setreadcallback(bind(&Channel::onmessage,clientchannel_));
    
}
Connection::~Connection()
{
    delete clientchannel_;
    delete clientsock_;
}