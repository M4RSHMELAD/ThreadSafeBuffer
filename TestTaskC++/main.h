#ifndef MAIN_H
#define MAIN_H

#include "ThreadSafeBuffer.h"
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <vector>


class SyncController{
    private:
        std::mutex mtx;
        bool ready = false;
        std::condition_variable cv;
    public:
        void notify();
        void wait();
};  
#endif