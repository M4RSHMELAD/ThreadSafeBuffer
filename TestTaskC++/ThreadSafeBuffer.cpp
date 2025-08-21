#include "ThreadSafeBuffer.h"
#include <iostream>
#include <sstream>
#include <algorithm>

void ThreadSafeBuffer::push_back(int value) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        buffer_.push_back(value);
    } // lock_guard автоматически освобождает мьютекс здесь
    
    // Логируем без блокировки основного мьютекса
    log("Added element: " + std::to_string(value));
}

void ThreadSafeBuffer::pop_back() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!buffer_.empty()) { // Исправлено условие
        int value = buffer_.back();
        buffer_.pop_back();
        log("Removed element: " + std::to_string(value));
    }
}

std::vector<int> ThreadSafeBuffer::read() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return buffer_;
}

void ThreadSafeBuffer::sort_ascending() {
    std::lock_guard<std::mutex> lock(mutex_);
    std::sort(buffer_.begin(), buffer_.end());
    log("Sorted in ascending order");
}

void ThreadSafeBuffer::sort_desceding() {
    std::lock_guard<std::mutex> lock(mutex_);
    std::sort(buffer_.rbegin(), buffer_.rend());
    log("Sorted in descending order");
}

void ThreadSafeBuffer::reverse() {
    std::lock_guard<std::mutex> lock(mutex_);
    std::reverse(buffer_.begin(), buffer_.end());
    log("Reversed buffer");
}

std::pair<int, int> ThreadSafeBuffer::count_even_odd_positions() const {
    std::lock_guard<std::mutex> lock(mutex_);
    int even = 0, odd = 0;
    for(size_t i = 0; i < buffer_.size(); i++) {
        (i % 2 == 0) ? even++ : odd++;
    }
    return {even, odd};
}

void ThreadSafeBuffer::log(const std::string& message) const {
    // Используем отдельный мьютекс для логирования
    std::lock_guard<std::mutex> lock(logMutex_);
    std::cout << "[LOG] " << message << std::endl;
}
int ThreadSafeBuffer::removeAt(int index) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (index < 0 || index >= static_cast<int>(buffer_.size())) {
        throw std::out_of_range("Index out of range");
    }
    int value = buffer_[index];
    buffer_.erase(buffer_.begin() + index);
    log("Removed element at index " + std::to_string(index) + ": " + std::to_string(value));
    return value;
}

void ThreadSafeBuffer::clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    buffer_.clear();
    log("Buffer cleared");
}

size_t ThreadSafeBuffer::size() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return buffer_.size();
}

bool ThreadSafeBuffer::empty() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return buffer_.empty();
}