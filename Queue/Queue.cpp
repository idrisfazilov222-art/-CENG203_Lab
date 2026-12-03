#include "Queue.h"
#include <iostream>
using namespace std;

Queue::Queue()
{
    front = nullptr;
    rear = nullptr;
    count = 0;
}

Queue::~Queue()
{
    while (front != nullptr) {
        Node* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;
}

void Queue::enqueue(int value)
{
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;

    if (rear == nullptr)            // empty queue
        front = newNode;
    else
        rear->next = newNode;
    rear = newNode;
    count++;
}

bool Queue::dequeue(int& value)
{
    if (front == nullptr)
        return false;

    Node* victim = front;
    value = victim->data;
    front = victim->next;
    if (front == nullptr)           // the queue became empty
        rear = nullptr;
    delete victim;
    count--;
    return true;
}

bool Queue::peekFront(int& value) const
{
    if (front == nullptr)
        return false;
    value = front->data;
    return true;
}

bool Queue::isEmpty() const
{
    return front == nullptr;
}

int Queue::size() const
{
    return count;
}

void Queue::display() const
{
    cout << "front -> ";
    for (Node* cur = front; cur != nullptr; cur = cur->next)
        cout << cur->data << " ";
    cout << "<- rear" << endl;
}
