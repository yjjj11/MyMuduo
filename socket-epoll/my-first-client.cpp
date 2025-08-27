#include<socket.h>
#include"client_socket.h"
using namespace yazi::utility;
using namespace yazi::socket;
using namespace std;



int main(int argc,char * argv[])
{
	Logger::instance()->open("./client.log");
	Logger::instance()->max(1024);
	//1.创建socket
	ClientSocket client("127.0.0.1",8080);
	//3.向服务端发送数据
	int confd=client.get_sockfd();
	char buffer[1024];
	for(int i=1;i<=10000;i++)
	{
		memset(buffer,0,sizeof(buffer));
		printf("please input: ");scanf("%s",buffer);
		
		if(send(confd,buffer,sizeof(buffer),0)<=0)
		{
			cout<<"send() failed\n";
			close(confd);
			return -1;
		}
		memset(buffer,0,sizeof buffer);
		if(recv(confd,buffer,sizeof(buffer),0)<=0)
		{
			cout<<"recv() failed\n";
			close(confd);
			return -1;
		}
		cout<<"recv:"<<buffer<<"\n";
	}
	//5.close the socket
	client.close();
	return 0;
}
