#pragma once
#include <condition_variable>
#include <mutex>

using namespace std;

class Event {
private:
    bool autoReset_;
    bool signaled_;
    mutex m_;
    condition_variable cv_;
public:
    explicit Event(bool autoReset = false) : autoReset_(autoReset), signaled_(false) {}

    void set() {
        {
            lock_guard<mutex> lk(m_);
            signaled_ = true;
        }
        if (autoReset_) cv_.notify_one(); else cv_.notify_all();
    }

    void reset() {
        lock_guard<mutex> lk(m_);
        signaled_ = false;
    }

    void wait() {
        unique_lock<mutex> lk(m_);
        cv_.wait(lk, [this] { return signaled_; });
        if (autoReset_) signaled_ = false;
    }
};