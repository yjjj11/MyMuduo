#include"Connection.h"

Connection::Connection(const std::unique_ptr<EventLoop>& loop, std::unique_ptr<Socket>clientsock)
:clientsock_(std::move(clientsock)),loop_(loop),disconnect_(false),\
clientchannel_(new Channel(loop->ep(), clientsock_->fd()))
{
    
    clientchannel_->enablereading();  // 注册读事件
    clientchannel_->useet();          // 使用边缘触发模式
    clientchannel_->setreadcallback(bind(&Connection::onmessage,this));
    clientchannel_->setclosecallback(bind(&Connection::closecallback,this));
    clientchannel_->seterrorcallback(bind(&Connection::errorcallback,this));
    clientchannel_->setwritecallback(bind(&Connection::writecallback,this));
}

Connection::~Connection()
{

}

void Connection::closecallback()  // TCP连接关闭（断开）的回调函数，供Channel回调。
{
    disconnect_=true;
    closecallback_(shared_from_this());  // 使用shared_from_this获取自身的shared_ptr
}

void Connection::errorcallback()  // TCP连接错误的回调函数，供Channel回调。
{
    disconnect_=true;
    errorcallback_(shared_from_this());  // 使用shared_from_this获取自身的shared_ptr
}

void Connection::setclosecallback(std::function<void(spConnection)> fn)  // TCP连接关闭（断开）的回调函数，供Channel回调。
{
    closecallback_ = fn;
}

void Connection::seterrorcallback(std::function<void(spConnection)> fn)  // TCP连接错误的回调函数，供Channel回调。
{
    errorcallback_ = fn;
}

void Connection::onmessage()
{
    char buffer[1024];
    
    // 循环读取所有可用数据（非阻塞模式下）
    while (true) 
    { 
        bzero(&buffer, sizeof(buffer));
        ssize_t nread = read(fd(), buffer, sizeof(buffer));

        if (nread > 0)  // 成功读取到数据
        {
            inputbuffer_.append(buffer,nread);
        } 
        // 读取被信号中断，继续尝试读取
        else if (nread == -1 && errno == EINTR) 
        { 
            continue;
        } 
        // 非阻塞IO下数据已读完（无更多数据）
        else if (nread == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) 
        { 
            
            while(true)
            {
                int len;
                memcpy(&len,inputbuffer_.data(),4);         //从缓冲区中接收长度
                if(inputbuffer_.size()<len+4)break;
                // cout<<inputbuffer_.data()<<"\n";
                std::string message(inputbuffer_.data()+4,len);
                inputbuffer_.erase(0,len+4);
                printf("message(eventfd=%d):%s\n",fd(),message.c_str());

                onmessagecallback_(shared_from_this(), message);  // 使用shared_from_this获取自身的shared_ptr
            }
            break;
        } 
        // 客户端主动断开连接（读返回0）
        else if (nread == 0) 
        { 
            clientchannel_->remove();
            closecallback();
            break;
        }
    }
}

void Connection::setonmessagecallback(std::function<void(spConnection, std::string&)> fn)
{
    onmessagecallback_ = fn;
}

void Connection::send(const char* data, size_t size)
{
    if(disconnect_==true)  
    {
        cout<<"客户端连接已经断开了，send()直接返回\n";
        return;
    }

    outputbuffer_.appendwithhead(data, size);  //把要发送的数据保存到Connection的发送缓冲区中
    //注册写事件
    clientchannel_->enablewriting();
}

void Connection::writecallback()
{
    //尝试将缓冲区中的内容全部发送出去
    int writen = ::send(fd(), outputbuffer_.data(), outputbuffer_.size(), 0);
    if (writen > 0)
        outputbuffer_.erase(0, writen);
    //没有数据了就结束
    if (outputbuffer_.size() == 0)
    {
        clientchannel_->disablewriting();
        sendcompletecallback_(shared_from_this());  // 使用shared_from_this获取自身的shared_ptr
    }
}

void Connection::setsendcompletecallback(std::function<void(spConnection)> fn)
{
    sendcompletecallback_ = fn;
}