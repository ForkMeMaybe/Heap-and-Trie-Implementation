#include <bits/stdc++.h>

using namespace std;

template<typename T>
class MaxHeap {
    T *arr;
    int count = 0;
    int size;


    int parentInd(int ind) {
        return (ind - 1) / 2;
    }

    int parent(int ind) {
        return this->arr[this->parentInd(ind)];
    }

    void swapp(int ind1, int ind2) {
        swap(this->arr[ind1], this->arr[ind2]);
    }

    void bubbleUp() {
        int ind = this->count - 1;

        while (ind > 0 && this->arr[ind] > this->parent(ind)) {
            swapp(ind, this->parentInd(ind));
            ind = this->parentInd(ind);
        }
    }

    int leftChildInd (int ind) {
        return (ind * 2) + 1;
    }

    int leftChild(int ind) {
        return this->arr[this->leftChildInd(ind)];
    }

    int rightChildInd (int ind) {
        return (ind * 2) + 2;
    }

    int rightChild(int ind) {
        return this->arr[this->rightChildInd(ind)];
    }

    bool hasLeftChild(int ind) {
        return this->leftChildInd(ind) <= this->count;
    }

    bool hasrightChild(int ind) {
        return this->rightChildInd(ind) <= this->count;
    }

    int largerChildIndex(int ind) {
        if(!this->hasLeftChild(ind))
            return ind;

        if(!this->hasrightChild(ind))
            return this->leftChildInd(ind);

        return this->leftChild(ind) > this->rightChild(ind) ? this->leftChildInd(ind) : this->rightChildInd(ind);
    }

    bool isValidParent(int ind) {
        if(!this->hasLeftChild(ind))
            return true;

        bool is_valid = this->arr[ind] >= this->leftChild(ind);

        if(this->hasrightChild(ind))
            is_valid = is_valid && this->arr[ind] >= this->rightChild(ind);

        return is_valid;
    }

    void bubbleDown() {
        int ind = 0;

        while(ind <= this->size && !this->isValidParent(ind)) {
            int largerInd = this->largerChildIndex(ind);
            swapp(ind, largerInd);
            ind = largerInd;
        }
    }

    T getMaxEle() {
        return this->arr[0];
    }


public:
    MaxHeap(int size): arr(new T[size]), size(size) {}

    bool isFull() {
        return this->count == this->size;
    }

    bool isEmpty() {
        return this->size == 0;
    }

    void insert(T val) {
        if(this->isFull())
            throw overflow_error("Max Heap is full.");

        this->arr[this->count++] = val;

        this->bubbleUp();
    }

    T remove() {
        if(this->isEmpty())
            throw underflow_error("Max Heap is empty.");

        T root = this->arr[0];
        this->arr[0] = this->arr[--this->count];
        
        this->bubbleDown();

        return root;
    }

    void print() {
        for(int i = 0; i < this->count; i++)
            cout << this->arr[i] << " ";
        cout << endl;
    }

    T getKthLargest(int k) {
        if(k < 1 && k > this->size)
            throw invalid_argument("k is invalid");

        for(int i = 0; i < k - 1; i++)
            this->remove();

        return this->getMaxEle();
    }
};


int main() {
    MaxHeap<int> h(5);
    h.insert(20);
    h.insert(17);
    h.insert(10);
    h.insert(16);
    h.insert(15);
    cout << h.remove() << endl;
    h.print();
    cout << h.getKthLargest(2) << endl;
}

