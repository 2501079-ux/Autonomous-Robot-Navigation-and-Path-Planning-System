#include "ds/Queue.hpp"

Queue::~Queue() {
    clear();
}

void Queue::enqueue(int value) {
    Node* node = new Node(value);
    if (back_ == nullptr) {
        front_ = node;
    } else {
        back_->next = node;
    }
    back_ = node;
    ++size_;
}

int Queue::dequeue() {
    if (front_ == nullptr) {
        throw std::underflow_error("cannot dequeue from an empty queue");
    }

    Node* node = front_;
    const int value = node->value;
    front_ = front_->next;
    if (front_ == nullptr) {
        back_ = nullptr;
    }
    delete node;
    --size_;
    return value;
}

bool Queue::empty() const noexcept {
    return front_ == nullptr;
}

std::size_t Queue::size() const noexcept {
    return size_;
}

void Queue::clear() noexcept {
    while (front_ != nullptr) {
        Node* node = front_;
        front_ = front_->next;
        delete node;
    }
    back_ = nullptr;
    size_ = 0;
}
