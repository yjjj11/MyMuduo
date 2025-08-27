#include"server_socket.h"
using namespace yazi::socket;
using namespace yazi::utility;
ServerSocket::ServerSocket(const string &ip,int port):Socket()
{
//	set_non_blocking();
	set_recv_buffer(10*1024);
	set_send_buffer(10*1024);
	set_linger(true,0);
	set_keepalive();
	set_reuseaddr();

	int opt=1;
//Preventing port numbers from being occupied when the server actively disconnects.
	setsockopt(m_sockfd,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));

	
	bind(ip,port);
	listen(1024);
	set_non_blocking();	
}
void ServerSocket::myclient(int sockfd)
{
	m_myclient=sockfd;
	m_client=Socket(sockfd);
}