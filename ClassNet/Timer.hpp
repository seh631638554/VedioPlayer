#ifndef TIMER_HPP
#define TIMER_HPP
#include <functional>
#include <stdint.h>
#include <memory>
#include <chrono>
#include <thread>
#include <map>
typedef std::function<bool(void)> TimerEvent;
typedef uint32_t TimerId;
typedef std::pair<int64_t, TimerId> EventKey;

class Timer
{
public:
	Timer(const TimerEvent& event, uint32_t msec)
		: event_callback_(event)
		, interval_(msec)
	{
	}

	static void Sleep(uint32_t msec)
	{ 
		std::this_thread::sleep_for(std::chrono::milliseconds(msec));
	}
private:
	friend class TimerQueue;

	void SetNextTimeout(int64_t time_point)
	{
		next_timeout_ = time_point + interval_;
	}

	int64_t getNextTimeout() const
	{
		return next_timeout_;
	}
	TimerEvent event_callback_ = [] { return false; };
	uint32_t interval_ = 0;
	int64_t  next_timeout_ = 0;
};

class TimerQueue
{
public:
    //添加定时任务
	TimerId AddTimer(const TimerEvent& event, uint32_t msec);
	//移除定时任务
    void RemoveTimer(TimerId timerId);
    //执行定时任务
	void HandleTimerEvent();
private:
	int64_t GetTimeNow();
	std::unordered_map<TimerId, std::shared_ptr<Timer>> timers_;
	std::map<EventKey, std::shared_ptr<Timer>> events_;
	uint32_t last_timer_id_ = 0;
};

#endif