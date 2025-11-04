#pragma once
#include "MiniList.hpp"

template<typename T>
class MiniQueue {
    MiniList<T> list_;
public:
    void push(const T& val) { list_.push_back(val); }
    void pop() { list_.pop_front(); }
    T& front() { return *list_.begin(); }
    bool empty() const { return list_.empty(); }
    size_t size() const { return list_.size(); }
};
