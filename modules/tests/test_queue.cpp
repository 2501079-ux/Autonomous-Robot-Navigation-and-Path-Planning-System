#include "ds/Queue.hpp"
#include "test_support.hpp"

#include <stdexcept>

int main() {
    Queue queue;
    require(queue.empty(), "new queue should be empty");
    bool threw = false;
    try {
        queue.dequeue();
    } catch (const std::underflow_error&) {
        threw = true;
    }
    require(threw, "empty dequeue should throw");

    queue.enqueue(4);
    queue.enqueue(9);
    require(queue.size() == 2, "queue size should track enqueues");
    require(queue.dequeue() == 4, "queue should be FIFO");
    require(queue.dequeue() == 9, "queue should be FIFO");
    require(queue.empty(), "dequeued queue should be empty");
    queue.enqueue(11);
    queue.clear();
    require(queue.empty(), "clear should empty the queue");
}
