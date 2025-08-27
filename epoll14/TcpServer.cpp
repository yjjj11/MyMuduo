#include"TcpServer.h"
TcpServer::TcpServer(const std::string &ip , const uint16_t port)
{
   acceptor_=new Acceptor(&loop_,ip,port);
   acceptor_->setnewconnection(std::bind(&TcpServer::newconnection,this,std::placeholders::_1));
    loop_.setepolltimeoutcallback(std::bind(&TcpServer::epolltimeout,this,std::placeholders::_1));
}
TcpServer::~TcpServer()
{
    delete acceptor_;//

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
    
    printf("accept client(fd=%d, ip=%s, port=%d) ok!\n", 
               conn->fd(), conn->ip().c_str(), conn->port());
    conmp[conn->fd()]=conn;    //存放对应的fd和connection便于未来删除
}

// 关闭客户端的连接，在Connection类中回调此函数。
void TcpServer::closeconnection(Connection *conn)
{
    printf("client(eventfd=%d) disconnected.\n", conn->fd());
    // close(conn->fd());     // 关闭客户端的fd。
    conmp.erase(conn->fd()); // 从map中删除conn。
    delete conn;
}

// 客户端的连接错误，在Connection类中回调此函数。
void TcpServer::errorconnection(Connection *conn)
{
    printf("client(eventfd=%d) error.\n", conn->fd());
    // close(conn->fd());     // 关闭客户端的fd。
    conmp.erase(conn->fd()); // 从map中删除conn。
    delete conn;
}

void TcpServer::onmessage(Connection* conn,std::string message)
{
    message="reply"+message;
    int len=message.size();
    std::string tmpbuf((char*)&len,4);  //设置头部的长度
    tmpbuf.append(message);

    // send(conn->fd(),tmpbuf.data(),tmpbuf.size(),0);
    conn->send(tmpbuf.data(),tmpbuf.size());
}

void TcpServer::sendcomplete(Connection* conn)
{
    printf("send complete.\n");
    //根据业务需求，在这里可以增加其他的代码
}

void TcpServer::epolltimeout(EventLoop* loop)
{
    printf("epoll_wait() timeout.\n");
}   