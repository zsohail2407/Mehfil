#include "TestFramework.h"
#include "ds/Stack.h"
#include "ds/CircularQueue.h"
#include "ds/LinkedList.h"
#include "ds/CircularLinkedList.h"

void testStack()
{
    std::cout<<"Stack\n";

    Stack<int> s;
    check(s.isEmpty(), "new stack is empty");
    check(s.top()==nullptr, "top of empty stack");
    check(!s.pop(), "pop on empty stack");

    s.push(10);
    s.push(20);
    s.push(30);
    check(s.size()==3, "size is 3");
    check(s.top()!=nullptr && *s.top()==30, "top is last pushed");

    Stack<int> copy(s);
    bool rightOrder=true;
    for (int i=30; i>=10; i=i-10)
    {
        if (copy.top()==nullptr || *copy.top()!=i)
        {
            rightOrder=false;
        }
        copy.pop();
    }
    check(rightOrder, "items come out last in first out");
    check(copy.isEmpty(), "copy is empty after popping all");
    check(s.size()==3, "original stack did not change");

    Stack<int> other;
    other.push(99);
    other=s;
    other.pop();
    check(other.size()==2 && *other.top()==20, "assignment");
    check(*s.top()==30, "assigned stack is separate");

    s.clear();
    check(s.isEmpty() && s.size()==0, "clear");
    s.push(5);
    check(s.top()!=nullptr && *s.top()==5, "push after clear");
}

void testCircularQueue()
{
    std::cout<<"Circular queue\n";

    CircularQueue<int> q;
    check(q.isEmpty(), "new queue is empty");
    check(q.peek()==nullptr, "peek on empty queue");
    check(!q.dequeue(), "dequeue on empty queue");

    for (int i=0; i<8; i++)
    {
        q.enqueue(i);
    }
    for (int i=0; i<5; i++)
    {
        q.dequeue();
    }
    check(q.size()==3 && *q.peek()==5, "first in first out");

    for (int i=8; i<13; i++)
    {
        q.enqueue(i);
    }
    check(q.size()==8 && *q.peek()==5, "queue wraps around");

    CircularQueue<int> copy(q);
    CircularQueue<int> other;
    other.enqueue(99);
    other=q;

    q.enqueue(13);
    bool rightOrder=true;
    for (int i=5; i<14; i++)
    {
        if (q.peek()==nullptr || *q.peek()!=i)
        {
            rightOrder=false;
        }
        q.dequeue();
    }
    check(rightOrder && q.isEmpty(), "order stays right after growing");

    bool copyRight=true;
    bool otherRight=true;
    for (int i=5; i<13; i++)
    {
        if (copy.peek()==nullptr || *copy.peek()!=i)
        {
            copyRight=false;
        }
        if (other.peek()==nullptr || *other.peek()!=i)
        {
            otherRight=false;
        }
        copy.dequeue();
        other.dequeue();
    }
    check(copyRight && copy.isEmpty(), "copy has the same items");
    check(otherRight && other.isEmpty(), "assignment has the same items");

    q.enqueue(1);
    q.clear();
    check(q.isEmpty() && q.peek()==nullptr, "clear");
    q.enqueue(2);
    check(*q.peek()==2, "enqueue after clear");
}

void testLinkedList()
{
    std::cout<<"Linked list\n";

    LinkedList<int> l;
    check(l.isEmpty(), "new list is empty");
    check(!l.removeFront() && !l.remove(1), "remove from empty list");

    l.insertEnd(20);
    l.insertEnd(30);
    l.insertFront(10);
    check(l.size()==3, "size is 3");
    check(*l.get(0)==10 && *l.get(1)==20 && *l.get(2)==30, "items are in order");
    check(l.get(3)==nullptr && l.get(-1)==nullptr, "get with wrong index");
    check(l.contains(20) && !l.contains(99), "contains");

    LinkedList<int> copy(l);
    LinkedList<int> other;
    other.insertEnd(99);
    other=l;

    check(l.remove(20), "remove from middle");
    check(*l.get(0)==10 && *l.get(1)==30, "list is still joined");
    check(l.remove(30), "remove last");
    l.insertEnd(40);
    check(l.size()==2 && *l.get(1)==40, "insertEnd after removing last");
    check(l.removeFront() && *l.get(0)==40, "removeFront");
    check(!l.remove(99), "remove missing item");

    check(copy.size()==3 && *copy.get(1)==20, "copy is separate");
    check(other.size()==3 && *other.get(0)==10, "assignment is separate");

    l.clear();
    check(l.isEmpty(), "clear");
    l.insertEnd(5);
    check(l.size()==1 && *l.get(0)==5, "insert after clear");
}

void testCircularLinkedList()
{
    std::cout<<"Circular linked list\n";

    CircularLinkedList<int> turns;
    check(turns.isEmpty() && turns.getCurrent()==nullptr, "new list is empty");

    turns.insert(1);
    turns.insert(2);
    turns.insert(3);
    check(turns.size()==3 && *turns.getCurrent()==1, "starts at first item");

    turns.moveNext();
    turns.moveNext();
    check(*turns.getCurrent()==3, "moves to next");
    turns.moveNext();
    check(*turns.getCurrent()==1, "goes back to start");

    check(turns.setCurrent(2) && *turns.getCurrent()==2, "setCurrent");
    check(!turns.setCurrent(99) && *turns.getCurrent()==2, "setCurrent with missing item");

    CircularLinkedList<int> copy(turns);
    CircularLinkedList<int> other;
    other.insert(99);
    other=turns;

    check(turns.remove(2) && *turns.getCurrent()==3, "removing current moves to next");
    check(turns.remove(3) && *turns.getCurrent()==1, "removing last goes to start");
    turns.insert(4);
    turns.moveNext();
    check(*turns.getCurrent()==4, "insert after removing last");
    check(!turns.remove(99), "remove missing item");

    check(copy.size()==3 && *copy.getCurrent()==2, "copy keeps current");
    check(other.size()==3 && *other.getCurrent()==2, "assignment keeps current");

    turns.remove(1);
    turns.remove(4);
    check(turns.isEmpty() && turns.getCurrent()==nullptr, "remove all items");

    copy.clear();
    check(copy.isEmpty() && copy.getCurrent()==nullptr, "clear");
}
