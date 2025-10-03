#include <vector>
#include <unistd.h>
#include <stdint.h>
#include "Channel.hpp"
#include "TaskScheduler.h"


class EventLoop 
{
public:
	EventLoop(const EventLoop&) = delete;
	EventLoop &operator = (const EventLoop&) = delete; 
	//启动线程池
    EventLoop(uint32_t num_threads =1);
	virtual ~EventLoop();

	std::shared_ptr<TaskScheduler> GetTaskScheduler();
	TimerId AddTimer(TimerEvent timerEvent, uint32_t msec);
	void RemoveTimer(TimerId timerId);	
	void UpdateChannel(ChannelPtr channel);
	void RemoveChannel(ChannelPtr& channel);
	void Loop();
	void Quit();
private:
	uint32_t num_threads_ = 1;
	uint32_t index_ = 1;
	std::vector<std::shared_ptr<TaskScheduler>> task_schedulers_;
	std::vector<std::shared_ptr<std::thread>> threads_;
};