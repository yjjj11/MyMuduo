#pragma once
#include"Epoll.h"
#include<functional>
#include<memory>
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

private:
    std::unique_ptr<Epoll> ep_;
    std::function<void(EventLoop*)> epolltimeoutcallback_;

};