#pragma once
#include <stdexcept>
#include <utility>

template<typename T>
class MiniList {
    struct Node {
        T value;
        Node* next;
        Node* prev;
        Node(const T& v): value(v), next(nullptr), prev(nullptr) {}
    };
    Node* head_;
    Node* tail_;
    size_t size_;

public:
    MiniList(): head_(nullptr), tail_(nullptr), size_(0) {}
    ~MiniList() { clear(); }

    void push_back(const T& val) {
        Node* node = new Node(val);
        if (!head_) head_ = tail_ = node;
        else { tail_->next = node; node->prev = tail_; tail_ = node; }
        ++size_;
    }

    void push_front(const T& val) {
        Node* node = new Node(val);
        if (!head_) head_ = tail_ = node;
        else { node->next = head_; head_->prev = node; head_ = node; }
        ++size_;
    }

    void pop_front() {
        if (!head_) throw std::out_of_range("List empty");
        Node* temp = head_;
        head_ = head_->next;
        if (head_) head_->prev = nullptr; else tail_ = nullptr;
        delete temp; --size_;
    }

    void pop_back() {
        if (!tail_) throw std::out_of_range("List empty");
        Node* temp = tail_;
        tail_ = tail_->prev;
        if (tail_) tail_->next = nullptr; else head_ = nullptr;
        delete temp; --size_;
    }

    void clear() {
        while (head_) pop_front();
    }

    size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }

    // --- Iterator ---
    struct Iterator {
        Node* node;
        Iterator(Node* n): node(n) {}
        T& operator*() const { return node->value; }
        Iterator& operator++() { node = node->next; return *this; }
        bool operator!=(const Iterator& other) const { return node != other.node; }
    };

    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }
};
