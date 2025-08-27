#include"client_socket.h"
using namespace yazi::socket;

ClientSocket::ClientSocket(const string& ip,int port):Socket()
{
	set_non_blocking();//设置为非阻塞io
	connect(ip,port);
}
