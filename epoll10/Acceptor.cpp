#include"Acceptor.h"

// 构造函数初始化（列表初始化 loop_ 成员）
Acceptor::Acceptor(EventLoop *loop, const std::string &ip, const uint16_t port)
    : loop_(loop) {
    // 2. 初始化服务端地址（IP + 端口）
    InetAddress servaddr(ip, port);                     
    servsock_=new ServerSocket(servaddr);
    acceptchannel_ = new Channel(loop_->ep(), servsock_->fd()); 
    // 7. 设置读回调（绑定 newconnection 函数，传递 servchannel、servsock 上下文）
    acceptchannel_->setreadcallback(
    std::bind(&Acceptor::newconnection, this)); 
    // 8. 启用读事件监听（让 epoll_wait 关注该 Channel 的读事件）
    acceptchannel_->enablereading();                       
}

Acceptor::~Acceptor() 
{
    delete servsock_;
    delete acceptchannel_;
}

#include"Connection.h"

void Acceptor::newconnection()  // 用于处理新的连接请求
{
    while (true) 
    {
        InetAddress clientaddr;
        int clientfd = servsock_->accept(clientaddr);

        if (clientfd < 0) 
        {
            // 情况1：暂时无新连接（非阻塞socket的正常行为）
            if (errno == EAGAIN || errno == EWOULDBLOCK) 
            {
                break;  // 退出循环，处理其他事件
            }
            // 情况2：被信号中断（如Ctrl+C），重试accept
            else if (errno == EINTR) 
            {
                continue;
            }
            // 情况3：发生错误（如文件描述符耗尽、权限问题等）
            else 
            {
                cerr << "accept() error: " << strerror(errno) << endl;
                exit(-1);
            }
        }                 
        Socket* clientsock=new Socket(clientfd);
        // 成功接受新连接，初始化客户端Channel
        newconnectioncb_(clientsock);
        printf("accept client(fd=%d, ip=%s, port=%d) ok!\n", 
               clientfd, clientaddr.ip(), clientaddr.port());
    }
}

 void Acceptor::setnewconnection(std::function<void(Socket*)> fn)
 {
    newconnectioncb_=fn;
 }