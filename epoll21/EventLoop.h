#pragma once
#include"Epoll.h"
#include<functional>
#include<memory>
#include<unistd.h>
#include<sys/syscall.h>
#include<mutex>
#include<queue>
#include<sys/eventfd.h>
class Epoll;
class EventLoop
{
public:
    EventLoop();
    ~EventLoop();

    void run();             //运行事件循环
    Epoll *ep();

    void setepolltimeoutcallback(std::function<void(EventLoop*)> fn);
    void removechannel(Channel* ch);
    void updatechannel(Channel* ch);
    bool isinloopthread();

    void queueinloop(std::function<void()> fn);
    void wakeup();
    void handlewakeup();
private:
    std::unique_ptr<Epoll> ep_;
    std::function<void(EventLoop*)> epolltimeoutcallback_;
    size_t threadid_;
    std::queue<std::function<void()>> taskqueue_;
    std::mutex mutex_;
    int wakeupfd_;

    std::unique_ptr<Channel> wakeupchannel_;
};