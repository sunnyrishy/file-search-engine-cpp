#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include<bits/stdc++.h>
#include<thread>
using namespace std;

// Thread-safe queue for tasks
template<typename T>
class ThreadSafeQueue {
private:
    queue<T> queue_;
    bool done_;

public:
    ThreadSafeQueue() : done_(false) {}
    
    void push(T item) {
        queue_.push(move(item));
    }
    
    bool pop(T& item) {
        if (queue_.empty()) {
            return false;
        }
        item = move(queue_.front());
        queue_.pop();
        return true;
    }
    
    void set_done() {
        done_ = true;
    }
    
    bool is_done() const {
        return done_ && queue_.empty();
    }
    
    size_t size() const {
        return queue_.size();
    }
};

#endif