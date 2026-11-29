#ifndef QUEUE_H
#define QUEUE_H

#include "LinkedList.h"

// First-in first-out queue built on the linked list.
// Used for normal delivery requests and for BFS.
//
// The queue does not manage nodes directly. It relies on LinkedList for
// storage, while keeping the usual queue operations small and clear.

template <typename T>
class Queue {
private:
    LinkedList<T> list;

public:
    // New items join the back. BFS uses this FIFO order to visit locations by level.
    // For normal deliveries, it also keeps earlier requests ahead in line.
    void enqueue(const T& value) { list.pushBack(value); }

    // dequeue requires a non-empty queue (check isEmpty() first).
    // Removing from the front preserves FIFO order.
    T dequeue() { return list.popFront(); }

    // Puts an item back at the front (used when a dispatch is undone).
    // This keeps the restored request ahead of requests that arrived later.
    void enqueueFront(const T& value) { list.pushFront(value); }

    bool isEmpty() const { return list.isEmpty(); }
    int size() const { return list.size(); }

    // BFS can inspect the next node without removing it from the queue.
    ListNode<T>* getHead() const { return list.getHead(); }
};

#endif
