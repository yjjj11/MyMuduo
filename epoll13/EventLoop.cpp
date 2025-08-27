#include"EventLoop.h"

EventLoop::EventLoop():ep_(new Epoll)
{

}
EventLoop::~EventLoop()
{
    delete ep_;
}
void EventLoop::run()
{
    while(true)
    {
        std::vector<Channel*>channels=ep_->loop();  //每一次都返回自己监听到的事件
        for(auto ch:channels)
        {
            ch->handleevent();     //处理返回的事件 
        }
    }
}

Epoll* EventLoop::ep()
{
    return ep_;
}