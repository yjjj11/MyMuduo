#include"EchoServer.h"

EchoServer::EchoServer(const std::string &ip, const uint16_t port,int threadnum) : tcpserver_(ip, port,threadnum)
{
    tcpserver_.setnewconnectioncb(std::bind(&EchoServer::HandleNewConnection, this, std::placeholders::_1));
    tcpserver_.setcloseconnectioncb(std::bind(&EchoServer::HandleClose, this, std::placeholders::_1));
    tcpserver_.seterrorconnectioncb(std::bind(&EchoServer::HandleError, this, std::placeholders::_1));
    tcpserver_.setonmessagecb(std::bind(&EchoServer::HandleMessage, this, std::placeholders::_1, std::placeholders::_2));
    tcpserver_.setsendcompletecb(std::bind(&EchoServer::HandleSendComplete, this, std::placeholders::_1));
    //tcpserver_.settimeoutcb(std::bind(&EchoServer::HandleTimeOut, this, std::placeholders::_1));
}
EchoServer::~EchoServer()
{
}

void EchoServer::Start()
{
    tcpserver_.start();
}
void EchoServer::HandleNewConnection(Connection* conn)
{ 
    // 处理新客户端连接请求，在TcpServer类中回调此函数。
    cout<<"EchoServer::HandleNewConnection() thread is "<<syscall(SYS_gettid)<<"\n";

}
void EchoServer::HandleClose(Connection *conn)
{ 
    // 关闭客户端的连接，在TcpServer类中回调此函数。
    std::cout<<"EchoServer Conn Closed\n";
}
void EchoServer::HandleError(Connection *conn)
{ 
    // 客户端的连接错误，在TcpServer类中回调此函数。
    std::cout<<"EchoServer Conn Error\n";
}
void EchoServer::HandleMessage(Connection *conn, std::string& message)
{ 
    cout<<"EchoServer::HandleMessage() thread is "<<syscall(SYS_gettid)<<"\n";
    // 处理客户端的请求报文，在TcpServer类中回调此函数
    message="reply"+message;
    conn->send(message.data(),message.size());
}

void EchoServer::HandleSendComplete(Connection *conn)
{ 
    // 数据发送完成后，在TcpServer类中回调此函数。
    std::cout<<"Message Send Complete\n";
}