#ifndef TASKSCHEDULER_H
#define TASKSCHEDULER_H

#include <cstdint>
#include "Timer.hpp"
#include "Channel.hpp"
#include <atomic>
#include <mutex>
#include <sys/epoll.h>

class TaskScheduler 
{
public:
    //通过id找到task
	TaskScheduler(int id=1);
	virtual ~TaskScheduler();
    
    //线程函数
	void Start();
	void Stop();
    //添加定时任务
	TimerId AddTimer(TimerEvent timerEvent, uint32_t msec);
	//删除定时任务
    void RemoveTimer(TimerId timerId);
    //更新channel事件
	virtual void UpdateChannel(ChannelPtr channel) { };
    //移除channel事件
	virtual void RemoveChannel(ChannelPtr& channel) { };
    // 处理用户事件
	virtual bool HandleEvent(int timeout) { return false; };

protected:
	std::atomic_bool is_shutdown_;
	std::mutex mutex_;
	TimerQueue timer_queue_;
};

class EpollTaskScheduler : public TaskScheduler
{
public:
	EpollTaskScheduler(int id = 0);
	virtual ~EpollTaskScheduler();
	void UpdateChannel(ChannelPtr channel);
	void RemoveChannel(ChannelPtr& channel);
	bool HandleEvent(int timeout);
private:
	void Update(int operation, ChannelPtr& channel);
	int epollfd_ = -1;
	std::mutex mutex_;
	std::unordered_map<int, ChannelPtr> channels_;
};

#endif