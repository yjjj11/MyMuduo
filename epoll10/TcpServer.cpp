#include"TcpServer.h"
#include"Connection.h"
TcpServer::TcpServer(const std::string &ip , const uint16_t port)
{
   acceptor_=new Acceptor(&loop_,ip,port);
   acceptor_->setnewconnection(std::bind(&TcpServer::newconnection,this,std::placeholders::_1));
}
TcpServer::~TcpServer()
{
    delete acceptor_;//
}   
void TcpServer::start()
{
    loop_.run();
}

void TcpServer::newconnection(Socket* clientsock)
{
    Connection*  conn=new Connection(&loop_,clientsock);
}