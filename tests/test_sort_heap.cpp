
#include "TestFramework.h"
#include <string>
#include "ds/Heap.h"

void testHeap()
{
    cout<<"--- Heap ---"<<endl;
    Heap<string> a;
    a.push("Gulberg",15);
    a.push("DHA",30);
    a.push("Johar Town",5);
    a.push("Model Town",20);
    check(a.top()=="Johar Town" && a.topPriority()==5,"min heap has the smallest on top");
    a.pop();
    check(a.top()=="Gulberg" && a.size()==3,"pop gives the next smallest");
    Heap<int> aa(false);
    int values[]={7,2,9,4,1,9,3};
    for(int v:values)
    {
        aa.push(v,v);
    }
    bool inOrder=true;
    long long last=aa.topPriority();
    while(!aa.isEmpty())
    {
        if(aa.topPriority()>last)
        {
            inOrder=false;
        }
        last=aa.topPriority();
        aa.pop();
    }
    check(inOrder,"max heap comes out biggest first");
    Heap<int> aaa;
    for(int i=500;i>0;i--)
    {
        aaa.push(i,i);
    }
    bool sorted=true;
    for(int i=1;i<=500;i++)
    {
        if(aaa.top()!=i)
        {
            sorted=false;
        }
        aaa.pop();
    }
    check(sorted && aaa.isEmpty(),"500 items come out in order");
    bool threw=false;
    try
    {
        aaa.pop();
    }
    catch(const runtime_error&)
    {
        threw=true;
    }
    check(threw,"throws when popping an empty heap");
}
