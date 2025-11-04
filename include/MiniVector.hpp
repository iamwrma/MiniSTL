#pragma once
#include <initializer_list>
#include <stdexcept>
#include <utility>
#include <algorithm>

template<typename T>
class MiniVector {
    T* data_;
    size_t size_;
    size_t capacity_;

    void reallocate(size_t newCap) {
        T* newData = static_cast<T*>(::operator new(sizeof(T) * newCap));
        for (size_t i = 0; i < size_; ++i)
            new (newData + i) T(std::move(data_[i]));
        for (size_t i = 0; i < size_; ++i)
            data_[i].~T();
        ::operator delete(data_);
        data_ = newData;
        capacity_ = newCap;
    }

public:
    // --- Constructors ---
    MiniVector() : data_(nullptr), size_(0), capacity_(0) {}
    MiniVector(std::initializer_list<T> init) : MiniVector() {
        reserve(init.size());
        for (auto& val : init) push_back(val);
    }

    MiniVector(const MiniVector& other) : MiniVector() {
        reserve(other.size_);
        for (auto& val : other) push_back(val);
    }

    MiniVector(MiniVector&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr; other.size_ = other.capacity_ = 0;
    }

    MiniVector& operator=(MiniVector other) noexcept {
        swap(other);
        return *this;
    }

    ~MiniVector() {
        clear();
        ::operator delete(data_);
    }

    // --- Modifiers ---
    void push_back(const T& val) {
        if (size_ == capacity_) reserve(capacity_ ? capacity_ * 2 : 2);
        new (data_ + size_) T(val);
        ++size_;
    }

    void push_back(T&& val) {
        if (size_ == capacity_) reserve(capacity_ ? capacity_ * 2 : 2);
        new (data_ + size_) T(std::move(val));
        ++size_;
    }

    template<typename... Args>
    T& emplace_back(Args&&... args) {
        if (size_ == capacity_) reserve(capacity_ ? capacity_ * 2 : 2);
        new (data_ + size_) T(std::forward<Args>(args)...);
        return data_[size_++];
    }

    void pop_back() {
        if (size_ == 0) throw std::out_of_range("pop_back on empty vector");
        data_[--size_].~T();
    }

    void clear() noexcept {
        for (size_t i = 0; i < size_; ++i)
            data_[i].~T();
        size_ = 0;
    }

    void reserve(size_t newCap) {
        if (newCap > capacity_) reallocate(newCap);
    }

    void resize(size_t newSize, const T& val = T()) {
        if (newSize > capacity_) reserve(newSize);
        if (newSize > size_) {
            for (size_t i = size_; i < newSize; ++i)
                new (data_ + i) T(val);
        } else {
            for (size_t i = newSize; i < size_; ++i)
                data_[i].~T();
        }
        size_ = newSize;
    }

    // --- Element access ---
    T& operator[](size_t idx) {
        return data_[idx];
    }

    const T& operator[](size_t idx) const {
        return data_[idx];
    }

    T& at(size_t idx) {
        if (idx >= size_) throw std::out_of_range("Vector index out of range");
        return data_[idx];
    }

    const T& at(size_t idx) const {
        if (idx >= size_) throw std::out_of_range("Vector index out of range");
        return data_[idx];
    }

    T& front() { return data_[0]; }
    const T& front() const { return data_[0]; }
    T& back() { return data_[size_ - 1]; }
    const T& back() const { return data_[size_ - 1]; }

    // --- Iterators ---
    T* begin() noexcept { return data_; }
    const T* begin() const noexcept { return data_; }
    T* end() noexcept { return data_ + size_; }
    const T* end() const noexcept { return data_ + size_; }

    // --- Capacity ---
    bool empty() const noexcept { return size_ == 0; }
    size_t size() const noexcept { return size_; }
    size_t capacity() const noexcept { return capacity_; }

    void swap(MiniVector& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }
};
