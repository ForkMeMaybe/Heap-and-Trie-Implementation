#include <iostream>
#include "MaxHeap.h"

template <typename T>
class PriorityQueueWithHeap {
    MaxHeap<T> heap;
public:

    PriorityQueueWithHeap(int size): heap(size) {}

    void enque(T val) {
        this->heap.insert(val);
    }

    T deque() {
        return this->heap.remove();
    }

    bool isEmpty() {
        return this->heap.isEmpty();
    }

    bool isFull() {
        return this->heap.isFull();
    }
};

int main() {
    PriorityQueueWithHeap<int> pq(5);
    pq.enque(5);
    pq.enque(4);
    pq.enque(3);
    pq.enque(2);
    pq.enque(1);
}
