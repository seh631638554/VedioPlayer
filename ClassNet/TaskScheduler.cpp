#include "TaskScheduler.h"
#include <iostream>


TaskScheduler::TaskScheduler(int id)
{
}

TaskScheduler::~TaskScheduler()
{
}

void TaskScheduler::Start()
{
    is_shutdown_ = false; 
    while(!is_shutdown_){
        //handle timer event
        this->timer_queue_.HandleTimerEvent();
        //handle io event
        this->HandleEvent();
    }
}

void TaskScheduler::Stop()
{
    is_shutdown_ = true;
}

TimerId TaskScheduler::AddTimer(TimerEvent timerEvent, uint32_t msec)
{
    return timer_queue_.AddTimer(timerEvent,msec);
    // return TimerId();
}

void TaskScheduler::RemoveTimer(TimerId timerId)
{
    timer_queue_.RemoveTimer(timerId);
}



EpollTaskScheduler::EpollTaskScheduler(int id)
{
}

EpollTaskScheduler::~EpollTaskScheduler()
{
}

void EpollTaskScheduler::UpdateChannel(ChannelPtr channel)
{
    std::lock_guard<std::mutex>lock(mutex_);
    int fd = channel->GetSocket();
    if(channels_.find(fd)!=channels_.end()){
        if(channel->IsNoneEvent()){
            //未绑定事件
            Update(EPOLL_CTL_DEL,channel);
            channels_.erase(fd);
        }else{
            Update(EPOLL_CTL_MOD,channel);
        }
    }else{
        if(!channel->IsNoneEvent()){
            channels_.emplace(fd,channel);
            Update(EPOLL_CTL_ADD,channel);
        }
    }
}

void EpollTaskScheduler::RemoveChannel(ChannelPtr &channel)
{
    std::lock_guard<std::mutex>lock(mutex_);
    int fd = channel->GetSocket();
    if(channels_.find(fd)!=channels_.end()){
        Update(EPOLL_CTL_DEL,channel);
        channels_.erase(fd);
    }
}


bool EpollTaskScheduler::HandleEvent(int timeout)
{
    struct epoll_event events[512] = {0};
    int eventNums  = -1;
    eventNums = epoll_wait(epollfd_,events,512,0);
    if(eventNums<0){
        if(errno!=EINTR){
            return false;
        }
    }
    for(int i =0 ;i<eventNums;i++){
        if(events[i].data.ptr!=nullptr){
            ((Channel*)events[i].data.ptr)->HandleEvent(events[i].events);
        }
    }

    return true;
}

void EpollTaskScheduler::Update(int operation, ChannelPtr &channel)
{
    struct epoll_event event = {0};
    if(operation!=EPOLL_CTL_DEL){
        event.data.ptr = channel.get();
        event.events = channel->GetEvents();
    }
    if(::epoll_ctl(epollfd_,operation,channel->GetSocket(),&event)<0){
        std::cout<<"修改epoll失败\n";
    }
}
