#include<socket.h>
#include"client_socket.h"
using namespace yazi::utility;
using namespace yazi::socket;
using namespace std;



int main(int argc,char * argv[])
{

	// if(argc!=5)
	// {
	// 	cout<<"Using:./my_first_client ip port filename filesize\n";
	// 	return -1;
	// }

	

	Logger::instance()->open("./client.log");
	Logger::instance()->max(1024);
	//1.创建socket
	ClientSocket client("127.0.0.1",8080);
	//3.向服务端发送数据
	for(int i=1;i<=1000;i++)
	{
		string data="hello world";
		data+=to_string(i)+" times\n";
    	client.send(data.c_str(),data.size());
		sleep(1);
	}
	

	//4.接收服务端返还的数据
	// char buf[1024]={0}; 
	// client.recv(buf,sizeof(buf));
	// printf("收到的内容是：%s\n",buf);

	// struct st_fileinfo{
	// 	char filename[256];
	// 	int filesize; //
	// }fileinfo;

	// memset(&fileinfo,0,sizeof(fileinfo));
	// strcpy(fileinfo.filename,argv[3]);
	// fileinfo.filesize=atoi(argv[4]);	//commplete file-information

	// if(client.send(&fileinfo,sizeof(fileinfo))==false){
	// 	error("send file failed at filestruct");
	// 	return -1;
	// }
	// else cout<<"The FileStruct = "<<fileinfo.filename<<"("<<fileinfo.filesize<<")\n";

	//waitting for confirmation message
	// char buf[3]={0};
	// if(client.recv(buf,2)==false){error("recv feedback faled");return -1;}
	// cout<<buf<<"\n";
	// if(strcmp(buf,"ok")!=0){cout<<"server didn't reply ok\n";return -1;}

	// cout<<"Server Has Been Reply\n";

	// //send file content
	// if(client.send(fileinfo.filename,fileinfo.filesize)==false)
	// {
	// 	error("sendfile after confirm failed");
	// 	return -1;
	// }
	// cout<<"Send File Succesfully\n";




	//5.close the socket
	client.close();
	return 0;
}
