#include "Channel.h"

// 构造函数实现
Channel::Channel(Epoll* ep, int fd) 
    : ep_(ep), fd_(fd) {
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