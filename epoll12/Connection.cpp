#include"Connection.h"

Connection::Connection(EventLoop *loop, Socket *clientsock):clientsock_(clientsock),loop_(loop)
{
    clientchannel_ = new Channel(loop->ep(), clientsock->fd());
    clientchannel_->enablereading();  // 注册读事件
    clientchannel_->useet();          // 使用边缘触发模式
    clientchannel_->setreadcallback(bind(&Channel::onmessage,clientchannel_));
    clientchannel_->setclosecallback(bind(&Connection::closecallback,this));
    clientchannel_->seterrorcallback(bind(&Connection::errorcallback,this));
}
Connection::~Connection()
{
    delete clientchannel_;
    delete clientsock_;
}

void Connection::closecallback()  // TCP连接关闭（断开）的回调函数，供Channel回调。
{
    closecallback_(this);
}

void Connection::errorcallback()  // TCP连接错误的回调函数，供Channel回调。
{
    errorcallback_(this);
}

void Connection::setclosecallback(std::function<void(Connection*)> fn)  // TCP连接关闭（断开）的回调函数，供Channel回调。
{
    closecallback_=fn;
}

void Connection::seterrorcallback(std::function<void(Connection*)> fn)  // TCP连接错误的回调函数，供Channel回调。
{
    errorcallback_=fn;
}