#pragma once

// Week 4: queue (FIFO) in a fixed-size array used as a ring.
// front and rear move forward with % capacity, so freed slots are reused.
class CircularQueue
{
private:
    int* items;
    int  capacity;
    int  front;                 // index of the first element
    int  rear;                  // index of the last element
    int  count;                 // number of elements (tells full from empty)

public:
    CircularQueue(int capacity = 5);
    ~CircularQueue();

    bool enqueue(int value);            // false = full
    bool dequeue(int& value);           // false = empty
    bool peekFront(int& value) const;
    bool isEmpty() const;
    bool isFull() const;
    int  size() const;
    void display() const;               // front -> ... -> rear (with indices)
};
