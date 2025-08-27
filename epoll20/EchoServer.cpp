#include"EchoServer.h"

EchoServer::EchoServer(const std::string &ip, const uint16_t port,int subthreadnum, \
int workthreadnum) : tcpserver_(ip, port,subthreadnum),threadpool_(workthreadnum,"WORKS")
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

void EchoServer::HandleNewConnection(spConnection conn)
{ 
    // 处理新客户端连接请求，在TcpServer类中回调此函数。
    //cout<<"EchoServer::HandleNewConnection() thread is "<<syscall(SYS_gettid)<<"\n";
}

void EchoServer::HandleClose(spConnection conn)
{ 
    // 关闭客户端的连接，在TcpServer类中回调此函数。
    //std::cout<<"EchoServer Conn Closed\n";
}

void EchoServer::HandleError(spConnection conn)
{ 
    // 客户端的连接错误，在TcpServer类中回调此函数。
    std::cout<<"EchoServer Conn Error\n";
}

void EchoServer::HandleMessage(spConnection conn, std::string& message)
{ 
    //cout<<"EchoServer::HandleMessage() thread is "<<syscall(SYS_gettid)<<"\n";
    //把业务添加到工作线程池中
    // 使用std::ref包装conn，避免智能指针被复制（延长生命周期）
    threadpool_.addtask(bind(&EchoServer::OnMessage,this,std::ref(conn),message));
}

void EchoServer::HandleSendComplete(spConnection conn)
{ 
    // 数据发送完成后，在TcpServer类中回调此函数。
    std::cout<<"Message Send Complete\n";
}

void EchoServer::OnMessage(spConnection conn, std::string& message)
{
    message="reply"+message;
    conn->send(message.data(),message.size());
}