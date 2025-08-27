#include<iostream>
#include<string>
#include<arpa/inet.h>
#include<unistd.h>
#include<string>
#include<sys/socket.h>
#include<netinet/in.h>
#include<cstring>
#include<csignal>
#include"socket/socket.h"
#include"socket/server_socket.h"
using namespace yazi::socket;
using namespace yazi::utility;
using namespace std;

void FathEXIT(int sig);//father process signal work func
void ChidEXIT(int sig);//kids process signal work func

ServerSocket server("127.0.0.1",8080);
int main(int argc,char* argv[])
{
	Logger::instance()->open("./server.log");

    for(int i=1;i<=64;i++)signal(i,SIG_IGN);//jiejue jiangshijinchengde wenti

	signal(SIGTERM,FathEXIT);
	signal(SIGINT,FathEXIT);//SIGTERM 15 SIGINT 2
    while(1)
    {
        //4.等待接收客户端连接
        int confd =server.accept();
        if(confd<0)return 1;
        server.myclient(confd);
        //5.接收客户端的数据
        int pid=fork();
        if(pid==-1){cout<<"fork()";return -1;}
        if(pid>0) {
            server.m_client.close();
            continue;
        }

        //close listening
        server.close();
        signal(SIGTERM,ChidEXIT);
        signal(SIGINT,SIG_IGN);

        while(true)
        {
            char buf[1024] = {0};
            int len=server.m_client.recv(buf,sizeof(buf)); // 留一个字节给结束符
            
            if(len <= 0)
            {
                if(len < 0)
                    printf("接收数据错误: error=%d errmsg=%s\n", errno, strerror(errno));
                else
                    printf("客户端已断开连接\n");
                
                close(confd);
                break;
            }
            cout<<buf<<"\n";
        }
        server.m_client.close();
        return 0;
        // // 添加字符串结束符
        // buf[len] = '\0';
        // // 输出时添加换行符，确保缓冲区刷新
        // printf("recv: confd=%d msg=%s\n", confd, buf);

        // //6.服务端向客户端发送数据
        // client.send(buf,len);
        

    //send file example
//         struct st_fileinfo{
// 		    char filename[256];
// 		    int filesize; //
//         }fileinfo;

//         memset(&fileinfo,0,sizeof(fileinfo));
//         if(client.recv(&fileinfo,sizeof(fileinfo))==false)
//         {
//             error("recv faled on recv-fileinfo-from-client");
//             return -1;
//         }
//         else cout<<"The FileStruct = "<<fileinfo.filename<<"("<<fileinfo.filesize<<")\n";

//         const char buf[] = "ok";
//         if(client.send(buf,strlen(buf))==false){debug("feedback eroor");return -1;};

//         if(client.recvfile("/home/ppsome/"+string(fileinfo.filename),fileinfo.filesize)==false)
//         {
//             cout<<"reciev filecontent failed\n";
//         }
//         else cout<<"Reciev File Succesfully\n";

   }

    
    
    //7.关闭socket（实际上while(1)永远不会执行到这里）
    server.close();
    debug("客户端已关闭");
    return 0;
}
    
void FathEXIT(int sig)
{
    signal(SIGINT,SIG_IGN);signal(SIGTERM,SIG_IGN);
    cout<<"The Father Exited , sig="<<sig<<"\n";
    kill(0,SIGTERM);//remind all chid-process to exit;

    server.close();

    exit(0);
}
void ChidEXIT(int sig)
{
    signal(SIGINT,SIG_IGN);signal(SIGTERM,SIG_IGN);
    cout<<"The Chid Exited , sig="<<sig<<"\n";
    server.m_client.close();

    exit(0);
}