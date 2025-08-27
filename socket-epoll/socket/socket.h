#pragma once
#include<iostream>
#include<string>
#include<fcntl.h>
#include<arpa/inet.h>
#include<cstring>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<sys/poll.h>
#include"Logger.h"
using std::string;
namespace yazi
{
	namespace socket
	{
		class Socket
		{
		public:
			Socket();
			virtual ~Socket();
			Socket(int sockfd);
			bool bind (const string &ip,int port);
			bool listen(int backlog);
			bool connect(const string &ip,int port);
			int accept();

			int send(const char*buf,int len);
			bool send(void *buffer,const size_t size );
			bool sendfile(const string & filename, const size_t size);
			
			int recv( char* buf,int len);
			//bool recv(void* buffer,const size_t size);
			bool recvfile(const string& filename,const size_t size);
			
			void close();

			bool set_non_blocking();
			bool set_send_buffer(int size);
			bool set_recv_buffer(int size);
			bool set_linger(bool active,int seconds);
			bool set_keepalive();
			bool set_reuseaddr();

			int get_sockfd();
		protected:
			string m_ip;
			int m_port;
			int m_sockfd;
		
		};
	}
}
