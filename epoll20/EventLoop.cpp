#include"EventLoop.h"
#include <sys/syscall.h>  
#include <unistd.h> 
EventLoop::EventLoop():ep_(new Epoll)
{

}
EventLoop::~EventLoop()
{
    // delete ep_;
}
void EventLoop::run()
{
    
    while(true)
    {
        std::vector<Channel*>channels=ep_->loop(-1);  //每一次都返回自己监听到的事件

        if(channels.size()==0)
        {
            epolltimeoutcallback_(this);
        }else{
            for(auto ch:channels)
            {
                ch->handleevent();     //处理返回的事件 
            }
        // }
        //  for(auto ch:channels)
        //     {
        //         ch->handleevent();     //处理返回的事件 
        //     }
        }
    }
}

Epoll* EventLoop::ep()
{
    return ep_.get();
}

void EventLoop::setepolltimeoutcallback(std::function<void(EventLoop*)> fn)
{
    epolltimeoutcallback_=fn;
}

void EventLoop::removechannel(Channel* ch)
{
    ep_->removechannel(ch);
}

void EventLoop::updatechannel(Channel* ch)
{
    ep_->updatechannel(ch);
}