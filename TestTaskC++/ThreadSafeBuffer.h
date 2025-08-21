
#ifndef THREAD_SAFE_BUFFER_H
#define THREAD_SAFE_BUFFER_H

#include <vector>
#include <thread>
#include <mutex>
#include <string>
#include <condition_variable>

class ThreadSafeBuffer{
    public:
        void push_back(int value);
        void pop_back();
        std::vector<int> read() const;
        void sort_ascending();
        void sort_desceding();
        void reverse();
        std::pair<int, int> count_even_odd_positions() const;
        void log(const std::string& message) const;
        void DeleteElement();
        int removeAt(int index);
        void clear();
        size_t size() const;
        bool empty() const;
    private:
        mutable std::mutex mutex_;
        mutable std::mutex logMutex_;
        std::condition_variable cv_;
        std::vector<int> buffer_;
};

#endif // THREAD_SAFE_BUFFER_H;