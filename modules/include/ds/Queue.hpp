#pragma once

#include <cstddef>
#include <stdexcept>

class Queue {
public:
    Queue() = default;
    ~Queue();

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(int value);
    int dequeue();
    bool empty() const noexcept;
    std::size_t size() const noexcept;
    void clear() noexcept;

private:
    struct Node {
        explicit Node(int item) : value(item) {}
        int value;
        Node* next = nullptr;
    };

    Node* front_ = nullptr;
    Node* back_ = nullptr;
    std::size_t size_ = 0;
};
