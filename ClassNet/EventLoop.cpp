#include "EventLoop.h"

EventLoop::EventLoop(uint32_t num_threads)
{
    this->Loop();
}

EventLoop::~EventLoop()
{
    this->Quit();
}

std::shared_ptr<TaskScheduler> EventLoop::GetTaskScheduler()
{
    if(task_schedulers_.size()==1){
        return task_schedulers_.at(0);
    }
    else{
        auto task_scheduler = task_schedulers_.at(index_);
        index_++;
        if(index_>=task_schedulers_.size()){
            index_ = 0;
        }
        return task_scheduler;
    }
    return nullptr;
}

TimerId EventLoop::AddTimer(TimerEvent timerEvent, uint32_t msec)
{
    if(task_schedulers_.size()>0){
        return task_schedulers_[0]->AddTimer(timerEvent,msec);
    }
    return 0;
}

void EventLoop::RemoveTimer(TimerId timerId)
{
    if(task_schedulers_.size()>0){
        return task_schedulers_[0]->RemoveTimer(timerId);
    }
}

void EventLoop::UpdateChannel(ChannelPtr channel)
{
    if(task_schedulers_.size()>0){
        task_schedulers_[0]->UpdateChannel(channel);
    }
}

void EventLoop::RemoveChannel(ChannelPtr &channel)
{
    if(task_schedulers_.size()>0){
        task_schedulers_[0]->RemoveChannel(channel);
    } 
}

void EventLoop::Loop()
{
    if(task_schedulers_.empty()){
        return;
    }
    for(uint32_t i = 0;i<num_threads_;++i){
        auto taskSchedulerPtr = std::make_shared<TaskScheduler>(EpollTaskScheduler(i));
        task_schedulers_.emplace_back(taskSchedulerPtr);
        std::shared_ptr<std::thread>thread(new std::thread(&TaskScheduler::Start,taskSchedulerPtr.get()));
        thread->native_handle();
        threads_.push_back(thread);
    }
}

void EventLoop::Quit()
{
    for(auto it : task_schedulers_){
        it->Stop();
    }
    for(auto it : threads_){
        if(it->joinable()){
            it->join();
        }
    }
    task_schedulers_.clear();
    threads_.clear();
}
