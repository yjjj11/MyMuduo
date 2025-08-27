#include "Channel.h"
#include"server_socket.h"
#include<functional>
#include"Connection.h"
using namespace std;
// 构造函数实现
Channel::Channel(Epoll* ep, int fd) 
    : ep_(ep), fd_(fd){
    // 构造逻辑可按需扩展，目前仅初始化成员
}

// 析构函数实现
Channel::~Channel() {
    // 不销毁 ep_ 和关闭 fd_，由外部管理生命周期
}

// 获取文件描述符
int Channel::fd() {
    return fd_;
}

// 启用边缘触发（设置 EPOLLET 标志）
void Channel::useet() {
    events_ |= EPOLLET;
}

// 启用读事件监听（添加 EPOLLIN 标志）
void Channel::enablereading() {
    events_ |= EPOLLIN;
    ep_->updatechannel(this);
}

// 标记 Channel 已加入 epoll 树
void Channel::setinepoll() {
    inepoll_ = true;
}

// 设置实际触发的事件（由 Epoll 调用填充）
void Channel::setrevents(uint32_t ev) {
    revents_ = ev;
}

// 检查是否已加入 epoll 树
bool Channel::inpoll() {
    return inepoll_;
}

// 获取期望监听的事件
uint32_t Channel::events() {
    return events_;
}

// 获取实际触发的事件
uint32_t Channel::revents() {
    return revents_;
}

void Channel::handleevent()
{
    // 对方关闭连接事件（检测到对端断开）
    if (revents_ & EPOLLRDHUP) 
    {
        // printf("client(eventfd=%d) disconnected.\n", fd_);
        // close(fd_);  // 关闭客户端文件描述符
        errorcallback_();
    } 
    // 可读事件（普通数据或带外数据）
    else if (revents_ & (EPOLLIN | EPOLLPRI)) 
    { 

        readcallback_();
    }
    // 可写事件（暂未实现具体逻辑）
    else if (revents_ & EPOLLOUT) 
    { 
        // 后续可添加发送数据的逻辑（如处理发送缓冲区满的情况）
    } 
    // 其他事件（视为错误）
    else 
    { 
        // 处理异常事件（如连接错误）
        // close(fd_);
        // cout << "confd= " << fd_ << " disconnect\n";
        closecallback_();
    }
}


void Channel::onmessage()
{
    char buffer[1024];
    
    // 循环读取所有可用数据（非阻塞模式下）
    while (true) 
    { 
        bzero(&buffer, sizeof(buffer));
        ssize_t nread = read(fd_, buffer, sizeof(buffer));

        if (nread > 0)  // 成功读取到数据
        {
            printf("recv(eventfd=%d): %s\n", fd_, buffer);
            send(fd_, buffer, strlen(buffer), 0);  // 回传数据
        } 
        // 读取被信号中断，继续尝试读取
        else if (nread == -1 && errno == EINTR) 
        { 
            continue;
        } 
        // 非阻塞IO下数据已读完（无更多数据）
        else if (nread == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) 
        { 
            break;
        } 
        // 客户端主动断开连接（读返回0）
        else if (nread == 0) 
        { 
            // printf("client(eventfd=%d) disconnected.\n", fd_);
            // close(fd_);  // 关闭客户端文件描述符
            closecallback_();
            break;
        }
    }
}

void Channel::setreadcallback(function<void()> fn)
{
    readcallback_=fn;   //将这个channel的事件设置为读报文事件
}

void Channel::setclosecallback(function<void()>fn)
{
    closecallback_=fn;
}

void Channel::seterrorcallback(function<void()>fn)
{
    errorcallback_=fn;
}