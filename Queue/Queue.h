#pragma once
#include "../LinkedList/Node.h"     // the same Node as LinkedList

// Week 4: queue (FIFO) built on a singly linked list with front and rear.
// enqueue at the rear, dequeue at the front - both O(1).
class Queue
{
private:
    Node* front;                // first element (leaves first)
    Node* rear;                 // last element  (arrived last)
    int   count;

public:
    Queue();
    ~Queue();

    void enqueue(int value);            // add at the rear
    bool dequeue(int& value);           // false = the queue is empty
    bool peekFront(int& value) const;
    bool isEmpty() const;
    int  size() const;
    void display() const;               // front -> ... -> rear
};
