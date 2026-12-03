#include "ArrayStack.h"
#include <iostream>
using namespace std;

ArrayStack::ArrayStack(int capacity)
{
    if (capacity < 1)
        capacity = 1;
    this->capacity = capacity;
    items = new int[capacity];
    top = -1;
}

ArrayStack::~ArrayStack()
{
    delete[] items;             // new[] needs delete[]
}

bool ArrayStack::push(int value)
{
    if (isFull())
        return false;
    items[++top] = value;
    return true;
}

bool ArrayStack::pop(int& value)
{
    if (isEmpty())
        return false;
    value = items[top--];
    return true;
}

bool ArrayStack::peek(int& value) const
{
    if (isEmpty())
        return false;
    value = items[top];
    return true;
}

bool ArrayStack::isEmpty() const
{
    return top == -1;
}

bool ArrayStack::isFull() const
{
    return top == capacity - 1;
}

int ArrayStack::size() const
{
    return top + 1;
}

void ArrayStack::display() const
{
    cout << "bottom -> ";
    for (int i = 0; i <= top; i++)
        cout << items[i] << " ";
    cout << "<- top" << endl;
}
