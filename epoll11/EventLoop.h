#pragma once
#include"Epoll.h"
class Epoll;
class EventLoop
{
public:
    EventLoop();
    ~EventLoop();

    void run();             //运行事件循环
    Epoll* ep();
private:
    Epoll *ep_;

};