#include "Labs.h"
#include "../Stack/Stack.h"
#include "../Stack/ArrayStack.h"
#include "../Queue/Queue.h"
#include "../Queue/CircularQueue.h"
#include <iostream>
#include <string>
using namespace std;

// Q: balanced brackets with an explicit Stack - ( ) [ ] { }
bool w4IsBalanced(const string& text)
{
    Stack st;
    for (char c : text) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);                     // char is stored as its int code
        }
        else if (c == ')' || c == ']' || c == '}') {
            int open = 0;
            if (!st.pop(open))              // a closing bracket with no partner
                return false;
            if ((c == ')' && open != '(') ||
                (c == ']' && open != '[') ||
                (c == '}' && open != '{'))
                return false;               // wrong kind of bracket
        }
    }
    return st.isEmpty();                    // every opening bracket closed?
}

// Q: reverse a string with a stack (LIFO)
string w4Reverse(const string& text)
{
    ArrayStack st((int)text.size() + 1);
    for (char c : text)
        st.push(c);
    string result;
    int c = 0;
    while (st.pop(c))
        result += (char)c;
    return result;
}

void runWeek04()
{
    cout << "--- Week 4: Stacks and Queues ---" << endl;
    cout << boolalpha;
    int value = 0;

    // ---------- Stack (linked list) ----------
    Stack s;
    cout << "[Stack] isEmpty = " << s.isEmpty() << endl;
    s.push(10);  s.push(20);  s.push(30);
    cout << "[Stack] after push 10 20 30: ";  s.display();
    s.peek(value);
    cout << "[Stack] peek = " << value << "  size = " << s.size() << endl;
    s.pop(value);
    cout << "[Stack] pop = " << value << " -> ";  s.display();
    while (s.pop(value)) { }
    cout << "[Stack] pop on an empty stack = " << s.pop(value) << endl;

    // ---------- ArrayStack (fixed array) ----------
    ArrayStack as(3);
    cout << "[ArrayStack] push 1 2 3 4: "
         << as.push(1) << " " << as.push(2) << " "
         << as.push(3) << " " << as.push(4) << " (overflow)" << endl;
    cout << "[ArrayStack] ";  as.display();
    as.pop(value);
    cout << "[ArrayStack] pop = " << value << "  size = " << as.size()
         << "  isFull = " << as.isFull() << endl;

    // ---------- Queue (linked list) ----------
    Queue q;
    q.enqueue(10);  q.enqueue(20);  q.enqueue(30);
    cout << "[Queue] after enqueue 10 20 30: ";  q.display();
    q.dequeue(value);
    cout << "[Queue] dequeue = " << value << " -> ";  q.display();
    q.peekFront(value);
    cout << "[Queue] front = " << value << "  size = " << q.size() << endl;
    while (q.dequeue(value)) { }
    cout << "[Queue] dequeue on an empty queue = " << q.dequeue(value) << endl;

    // ---------- CircularQueue (array as a ring) ----------
    CircularQueue cq(4);
    for (int i = 1; i <= 4; i++)
        cq.enqueue(i * 10);
    cout << "[CircularQueue] full = " << cq.isFull()
         << "  enqueue(50) = " << cq.enqueue(50) << endl;
    cout << "[CircularQueue] ";  cq.display();
    cq.dequeue(value);
    cq.dequeue(value);
    cq.enqueue(50);
    cq.enqueue(60);                         // the rear wraps around to index 0, 1
    cout << "[CircularQueue] after 2 x dequeue, enqueue 50 60: ";  cq.display();

    // ---------- Applications ----------
    const string tests[] = { "(a+b)*[c-d]", "{[()]}", "(a+b))", "([)]", "((" };
    for (const string& t : tests)
        cout << "[Brackets] " << t << " -> balanced = " << w4IsBalanced(t) << endl;
    cout << "[Reverse] CENG203 -> " << w4Reverse("CENG203") << endl;

    cout << noboolalpha;
}
