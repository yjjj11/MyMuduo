#include"ThreadPoll.h"
#include<iostream>
using namespace std;
ThreadPool::ThreadPool(size_t threadnum):stop_(false)
{
    for(int i=0;i<threadnum;i++)
    {
        threads_.emplace_back([this]{
            cout<<"create thread= "<<syscall(SYS_gettid)<<"\n";//显示线程id

            while(stop_==false)
            {
                function<void()>task;   //用于存放出对的元素
                {
                    unique_lock<mutex> lock(mutex_);

                    condition_.wait(lock,[this]{
                        return (stop_==true)||(taskqueue_.empty()==false);
                    });

                    if(this->stop_==true&&taskqueue_.empty()==true)return;

                    task=move(taskqueue_.front());
                    taskqueue_.pop();
                    cout<<"thread is "<<syscall(SYS_gettid)<<"\n";
                    task();//执行任务
                }
            }
        });
    }
}


void ThreadPool::addtask(function<void()> task)
{
    lock_guard<mutex> lock(mutex_);
    taskqueue_.push(task);
    condition_.notify_one();    //唤醒一个线程
}

ThreadPool::~ThreadPool()
{
    stop_=true;

    condition_.notify_all();//唤醒全部线程
    for(auto &th:threads_) th.join();//等待全部任务执行完后退出
}