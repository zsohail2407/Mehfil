#include "TestFramework.h"
#include "ds/Stack.h"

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

    // copy ko khali karo, asal stack waisa hi rehna chahiye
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
