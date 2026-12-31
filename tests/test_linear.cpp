#include "TestFramework.h"
#include "ds/Stack.h"
#include "ds/CircularQueue.h"
#include "ds/LinkedList.h"
#include "ds/CircularLinkedList.h"

void testStack()
{
    cout<<"stack"<<endl;
    Stack<int> s;
    check(!s.pop(), "pop on empty stack");
    s.push(10);
    s.push(20);
    s.push(30);
    check(*s.top()==30, "top is 30");
    s.pop();
    check(*s.top()==20, "top is 20 after pop");
    Stack<int> copy(s);
    copy.pop();
    check(s.size()==2, "copy is separate");
    cout<<endl;
}

void testCircularQueue()
{
    cout<<"circular queue"<<endl;
    CircularQueue<int> q;
    check(!q.dequeue(), "dequeue on empty queue");
    for (int i=0; i<8; i++)
    {
        q.enqueue(i);
    }
    q.dequeue();
    q.dequeue();
    check(*q.peek()==2, "first in first out");
    q.enqueue(8);
    q.enqueue(9);
    check(q.size()==8 && *q.peek()==2, "wraps around");
    q.enqueue(10);
    bool order=true;
    for (int i=2; i<=10; i++)
    {
        if (*q.peek()!=i)
        {
            order=false;
        }
        q.dequeue();
    }
    check(order && q.isEmpty(), "order is right after growing");
    cout<<endl;
}

void testLinkedList()
{
    cout<<"linked list"<<endl;
    LinkedList<int> l;
    l.insertEnd(20);
    l.insertEnd(30);
    l.insertFront(10);
    check(*l.get(0)==10 && *l.get(1)==20 && *l.get(2)==30, "items are in order");
    l.remove(20);
    check(l.size()==2 && *l.get(1)==30, "remove from middle");
    l.remove(30);
    l.insertEnd(40);
    check(*l.get(1)==40, "insert after removing last");
    check(!l.remove(99), "remove missing item");
    LinkedList<int> copy(l);
    copy.clear();
    check(l.size()==2, "copy is separate");
    cout<<endl;
}

void testCircularLinkedList()
{
    cout<<"circular linked list"<<endl;
    CircularLinkedList<string> turns;
    turns.insert("Zoha");
    turns.insert("Zainab");
    turns.insert("Ali");
    check(*turns.getCurrent()=="Zoha", "starts at first person");
    turns.moveNext();
    turns.moveNext();
    check(*turns.getCurrent()=="Ali", "moves to next person");
    turns.moveNext();
    check(*turns.getCurrent()=="Zoha", "goes back to start");
    turns.remove("Zoha");
    check(turns.size()==2 && *turns.getCurrent()=="Zainab", "remove current person");
    cout<<endl;
}
