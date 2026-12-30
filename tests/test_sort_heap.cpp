#include <iostream>
#include <string>
#include "ds/Heap.h"
#include "ds/MergeSort.h"
using namespace std;

void testHeap()
{
    cout<<"heap"<<endl;
    Heap<int> a;
    a.push(5,5);
    a.push(1,1);
    a.push(9,9);
    a.push(3,3);
    a.display();
    cout<<a.top()<<endl;
    a.pop();
    cout<<a.top()<<endl;
    Heap<string> aa(false);
    aa.push("Gulberg",15);
    aa.push("DHA",30);
    aa.push("Johar Town",5);
    cout<<aa.top()<<endl;
    cout<<endl;
}

void testMergeSort()
{
    cout<<"merge sort"<<endl;
    DynamicArray<int> a;
    a.pushBack(5);
    a.pushBack(3);
    a.pushBack(9);
    a.pushBack(1);
    a.pushBack(7);
    a.display();
    mergeSort(a);
    a.display();
    DynamicArray<string> aa;
    aa.pushBack("Model Town");
    aa.pushBack("DHA");
    aa.pushBack("Gulberg");
    mergeSort(aa);
    aa.display();
    cout<<endl;
}
