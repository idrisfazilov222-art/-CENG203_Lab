#pragma once

// Week 4: stack (LIFO) stored in a fixed-size array.
// top = index of the top element, -1 = empty.
class ArrayStack
{
private:
    int* items;                 // the array on the heap
    int  capacity;              // maximum number of elements
    int  top;                   // index of the top element (-1 = empty)

public:
    ArrayStack(int capacity = 10);
    ~ArrayStack();

    bool push(int value);           // false = the stack is full (overflow)
    bool pop(int& value);           // false = the stack is empty (underflow)
    bool peek(int& value) const;
    bool isEmpty() const;
    bool isFull() const;
    int  size() const;
    void display() const;           // bottom -> top
};
