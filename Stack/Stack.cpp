#include "Stack.h"
#include <iostream>
using namespace std;

Stack::Stack()
{
    topNode = nullptr;
    count = 0;
}

Stack::~Stack()
{
    while (topNode != nullptr) {
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
}

void Stack::push(int value)
{
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = topNode;
    topNode = newNode;
    count++;
}

bool Stack::pop(int& value)
{
    if (topNode == nullptr)
        return false;

    Node* victim = topNode;
    value = victim->data;
    topNode = victim->next;
    delete victim;
    count--;
    return true;
}

bool Stack::peek(int& value) const
{
    if (topNode == nullptr)
        return false;
    value = topNode->data;
    return true;
}

bool Stack::isEmpty() const
{
    return topNode == nullptr;
}

int Stack::size() const
{
    return count;
}

void Stack::display() const
{
    cout << "top -> ";
    for (Node* cur = topNode; cur != nullptr; cur = cur->next)
        cout << cur->data << " ";
    cout << "<- bottom" << endl;
}
