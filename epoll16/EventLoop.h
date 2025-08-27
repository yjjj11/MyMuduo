#pragma once
#include"Epoll.h"
#include<functional>
class Epoll;
class EventLoop
{
public:
    EventLoop();
    ~EventLoop();

    void run();             //运行事件循环
    Epoll* ep();

    void setepolltimeoutcallback(std::function<void(EventLoop*)> fn);
private:
    Epoll *ep_;
    std::function<void(EventLoop*)> epolltimeoutcallback_;

};