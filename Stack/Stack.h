#pragma once
#include "../LinkedList/Node.h"     // the same Node as LinkedList

// Week 4: stack (LIFO) built on a singly linked list.
// push and pop work at the head, so both are O(1).
class Stack
{
private:
    Node* topNode;              // top of the stack (nullptr = empty)
    int   count;                // number of elements

public:
    Stack();
    ~Stack();

    void push(int value);           // put on top
    bool pop(int& value);           // false = the stack is empty
    bool peek(int& value) const;    // look at the top, remove nothing
    bool isEmpty() const;
    int  size() const;
    void display() const;           // top -> ... -> bottom
};
