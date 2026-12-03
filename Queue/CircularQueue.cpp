#include "CircularQueue.h"
#include <iostream>
using namespace std;

CircularQueue::CircularQueue(int capacity)
{
    if (capacity < 1)
        capacity = 1;
    this->capacity = capacity;
    items = new int[capacity];
    front = 0;
    rear = -1;
    count = 0;
}

CircularQueue::~CircularQueue()
{
    delete[] items;
}

bool CircularQueue::enqueue(int value)
{
    if (isFull())
        return false;
    rear = (rear + 1) % capacity;       // wrap around at the end
    items[rear] = value;
    count++;
    return true;
}

bool CircularQueue::dequeue(int& value)
{
    if (isEmpty())
        return false;
    value = items[front];
    front = (front + 1) % capacity;
    count--;
    return true;
}

bool CircularQueue::peekFront(int& value) const
{
    if (isEmpty())
        return false;
    value = items[front];
    return true;
}

bool CircularQueue::isEmpty() const
{
    return count == 0;
}

bool CircularQueue::isFull() const
{
    return count == capacity;
}

int CircularQueue::size() const
{
    return count;
}

void CircularQueue::display() const
{
    cout << "front -> ";
    for (int i = 0; i < count; i++) {
        int index = (front + i) % capacity;
        cout << items[index] << "[" << index << "] ";
    }
    cout << "<- rear" << endl;
}
