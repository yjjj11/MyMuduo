#include"EventLoop.h"
#include <sys/syscall.h>  
#include <unistd.h> 
EventLoop::EventLoop():ep_(new Epoll),wakeupfd_(eventfd(0,EFD_NONBLOCK)),\
wakeupchannel_(new Channel(ep_.get(),wakeupfd_))
{
    wakeupchannel_->setreadcallback(std::bind(&EventLoop::handlewakeup, this));
    wakeupchannel_->enablereading();
}
EventLoop::~EventLoop()
{
    // delete ep_;
}
void EventLoop::run()
{
    threadid_=syscall(SYS_gettid);//获取线程id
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

bool EventLoop::isinloopthread()
{
    return threadid_==syscall(SYS_gettid);
}

void EventLoop::queueinloop(std::function<void()> fn)
{
    {
        std::lock_guard<std::mutex> gd(mutex_);
        taskqueue_.push(fn);
    }
    wakeup();
}

void EventLoop::wakeup()
{
    uint64_t val=1;
    write(wakeupfd_,&val,sizeof(val));
}
void EventLoop::handlewakeup()
{
    cout<<"handlewakeup() thread is "<<syscall(SYS_gettid);
    uint64_t val;
    read(wakeupfd_,&val,sizeof(val));
    std::function<void()>fn;
    std::lock_guard<std::mutex> gd(mutex_);
    while(taskqueue_.size()>0)
    {
        fn=std::move(taskqueue_.front());
        taskqueue_.pop();
        fn();
    }
}   