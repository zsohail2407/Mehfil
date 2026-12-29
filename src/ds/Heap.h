#pragma once
#include <iostream>
#include <stdexcept>
#include "ds/DynamicArray.h"
using namespace std;

template <typename T>
class Heap
{
private:
    struct HeapItem
    {
        T data;
        long long priority;
        HeapItem()
        {
            priority=0;
        }
        HeapItem(const T& value, long long p)
        {
            data=value;
            priority=p;
        }
    };
    DynamicArray<HeapItem> items;
    bool isMinHeap;
    bool comesBefore(int a, int b) const
    {
        if(isMinHeap)
        {
            return items[a].priority<items[b].priority;
        }
        return items[a].priority>items[b].priority;
    }
    void swapItems(int a, int b)
    {
        HeapItem temp=items[a];
        items[a]=items[b];
        items[b]=temp;
    }
    void siftUp(int index)
    {
        while(index>0)
        {
            int parent=(index-1)/2;
            if(!comesBefore(index,parent))
            {
                break;
            }
            swapItems(index,parent);
            index=parent;
        }
    }
    void siftDown(int index)
    {
        while(true)
        {
            int left=2*index+1;
            int right=2*index+2;
            int aa=index;
            if(left<items.size() && comesBefore(left,aa))
            {
                aa=left;
            }
            if(right<items.size() && comesBefore(right,aa))
            {
                aa=right;
            }
            if(aa==index)
            {
                break;
            }
            swapItems(index,aa);
            index=aa;
        }
    }
public:
    Heap()
    {
        isMinHeap=true;
    }
    Heap(bool minHeap)
    {
        isMinHeap=minHeap;
    }
    void push(const T& val, long long priority)
    {
        items.pushBack(HeapItem(val,priority));
        siftUp(items.size()-1);
    }
    void pop()
    {
        if(isEmpty())
        {
            throw runtime_error("The heap is empty");
        }
        items[0]=items[items.size()-1];
        items.popBack();
        if(!isEmpty())
        {
            siftDown(0);
        }
    }
    T& top()
    {
        if(isEmpty())
        {
            throw runtime_error("The heap is empty");
        }
        return items[0].data;
    }
    long long topPriority() const
    {
        if(isEmpty())
        {
            throw runtime_error("The heap is empty");
        }
        return items[0].priority;
    }
    bool isEmpty() const
    {
        return items.isEmpty();
    }
    int size() const
    {
        return items.size();
    }
    void clear()
    {
        items.clear();
    }
    void display() const
    {
        if(isEmpty())
        {
            cout<<"Heap is empty"<<endl;
            return;
        }
        for(int i=0;i<items.size();i++)
        {
            cout<<items[i].data<<"("<<items[i].priority<<") ";
        }
        cout<<endl;
    }
};
