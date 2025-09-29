#include "Timer.hpp"

TimerId TimerQueue::AddTimer(const TimerEvent &event, uint32_t msec)
{
    TimerId timerId = ++last_timer_id_;
    auto timer = std::make_shared<Timer>(event,msec);
    timer->SetNextTimeout(GetTimeNow());
    timers_.emplace(timerId,timer);
    events_.emplace(std::pair<uint64_t,TimerId>(timer->getNextTimeout(),timerId),timer);
    return timerId;
}

void TimerQueue::RemoveTimer(TimerId timerId)
{
    auto iter = timers_.find(timerId);
    if(iter == timers_.end())
        return;
    int64_t nextTime = iter->second->getNextTimeout();
    events_.erase(std::pair<uint64_t,TimerId>(nextTime,timerId));
    timers_.erase(timerId);
}

void TimerQueue::HandleTimerEvent()
{
    if(timers_.empty()) return;
    int64_t timePoint = GetTimeNow();
    while(!timers_.empty()){
        auto event = events_.begin();
        if(event->first.first<=timePoint){
            bool retry = event->second->event_callback_();
            if(retry){

                event->second->SetNextTimeout(timePoint);
                auto timePtr = std::move(event->second);
                events_.erase(event);
                events_.emplace(EventKey(timePtr->getNextTimeout(),event->first.second),timePtr);

            }else{
                timers_.erase(event->first.second);
                events_.erase(event);
            }

        }

    }


}

int64_t TimerQueue::GetTimeNow()
{
    return 0;
}
