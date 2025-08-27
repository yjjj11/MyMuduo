#include"TcpServer.h"
TcpServer::TcpServer(const std::string &ip , const uint16_t port)
{
   acceptor_=new Acceptor(&loop_,ip,port);
   acceptor_->setnewconnection(std::bind(&TcpServer::newconnection,this,std::placeholders::_1));
   loop_.setepolltimeoutcallback(std::bind(&TcpServer::epolltimeout,this,std::placeholders::_1));
}

TcpServer::~TcpServer()
{
    delete acceptor_;
    
    for(auto &con:conmp)
    {   
        delete con.second;
    }
}   

void TcpServer::start()
{
    loop_.run();
}

void TcpServer::newconnection(Socket* clientsock)
{
    Connection*  conn=new Connection(&loop_,clientsock);
    conn->setclosecallback(std::bind(&TcpServer::closeconnection,this,std::placeholders::_1));
    conn->seterrorcallback(std::bind(&TcpServer::errorconnection,this,std::placeholders::_1));
    conn->setonmessagecallback(std::bind(&TcpServer::onmessage,this,std::placeholders::_1,std::placeholders::_2));
    conn->setsendcompletecallback(std::bind(&TcpServer::sendcomplete,this,std::placeholders::_1));
    
   // printf("accept client(fd=%d, ip=%s, port=%d) ok!\n", 
               //conn->fd(), conn->ip().c_str(), conn->port());
    conmp[conn->fd()]=conn;

    // 添加回调函数判断
    if (newconnectioncb_)
    {
        newconnectioncb_(conn);
    }
}

// 关闭客户端的连接，在Connection类中回调此函数。
void TcpServer::closeconnection(Connection *conn)
{
    // 添加回调函数判断
    if (closeconnectioncb_)
    {
        closeconnectioncb_(conn);
    }

    //printf("client(eventfd=%d) disconnected.\n", conn->fd());
    conmp.erase(conn->fd());
    delete conn;
}

// 客户端的连接错误，在Connection类中回调此函数。
void TcpServer::errorconnection(Connection *conn)
{
    // 添加回调函数判断
    if (errorconnectioncb_)
    {
        errorconnectioncb_(conn);
    }

    //printf("client(eventfd=%d) error.\n", conn->fd());
    conmp.erase(conn->fd());
    delete conn;
}

void TcpServer::onmessage(Connection* conn,std::string& message)
{
    // 添加回调函数判断
    if (onmessagecb_)
    {
        onmessagecb_(conn,message);
    }
}

void TcpServer::sendcomplete(Connection* conn)
{
    //printf("send complete.\n");
    // 添加回调函数判断
    if (sendcompletecb_)
    {
        sendcompletecb_(conn);
    }
}

void TcpServer::epolltimeout(EventLoop* loop)
{
    printf("epoll_wait() timeout.\n");
    // 已有的判断保持不变，这里使用了另一种等价的判断方式
    if(timeoutcb_)
    {
        timeoutcb_(loop);
    }
}   

// 设置新连接回调函数
void TcpServer::setnewconnectioncb(std::function<void(Connection*)> fn) {
    newconnectioncb_ = fn;
}

// 设置连接关闭回调函数
void TcpServer::setcloseconnectioncb(std::function<void(Connection*)> fn) {
    closeconnectioncb_ = fn;
}

// 设置连接错误回调函数
void TcpServer::seterrorconnectioncb(std::function<void(Connection*)> fn) {
    errorconnectioncb_ = fn;
}

// 设置消息处理回调函数
void TcpServer::setonmessagecb(std::function<void(Connection*, std::string &message)> fn) {
    onmessagecb_ = fn;
}

// 设置发送完成回调函数
void TcpServer::setsendcompletecb(std::function<void(Connection*)> fn) {
    sendcompletecb_ = fn;
}

// 设置超时回调函数
void TcpServer::settimeoutcb(std::function<void(EventLoop*)> fn) {
    timeoutcb_ = fn;
}
