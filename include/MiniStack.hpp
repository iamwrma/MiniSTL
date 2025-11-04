#pragma once
#include "MiniVector.hpp"

template<typename T>
class MiniStack {
    MiniVector<T> data_;
public:
    void push(const T& val) { data_.push_back(val); }
    void pop() { data_.pop_back(); }
    T& top() { return data_.back(); }
    const T& top() const { return data_.back(); }
    bool empty() const { return data_.empty(); }
    size_t size() const { return data_.size(); }
};
