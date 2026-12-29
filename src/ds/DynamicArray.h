#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class DynamicArray
{
private:
    T* arr;
    int count;
    int capacity;
    void grow()
    {
        capacity=capacity*2;
        T* temp=new T[capacity];
        for(int i=0;i<count;i++)
        {
            temp[i]=arr[i];
        }
        delete[] arr;
        arr=temp;
    }
public:
    DynamicArray()
    {
        capacity=4;
        count=0;
        arr=new T[capacity];
    }
    DynamicArray(const DynamicArray& other)
    {
        capacity=other.capacity;
        count=other.count;
        arr=new T[capacity];
        for(int i=0;i<count;i++)
        {
            arr[i]=other.arr[i];
        }
    }
    DynamicArray& operator=(const DynamicArray& other)
    {
        if(this==&other)
        {
            return *this;
        }
        T* temp=new T[other.capacity];
        for(int i=0;i<other.count;i++)
        {
            temp[i]=other.arr[i];
        }
        delete[] arr;
        arr=temp;
        capacity=other.capacity;
        count=other.count;
        return *this;
    }
    ~DynamicArray()
    {
        delete[] arr;
    }
    void pushBack(const T& val)
    {
        if(count==capacity)
        {
            grow();
        }
        arr[count]=val;
        count++;
    }
    void popBack()
    {
        if(isEmpty())
        {
            throw runtime_error("The array is empty");
        }
        count--;
    }
    void insertAt(int index, const T& val)
    {
        if(index<0 || index>count)
        {
            throw out_of_range("Index is out of range");
        }
        if(count==capacity)
        {
            grow();
        }
        for(int i=count;i>index;i--)
        {
            arr[i]=arr[i-1];
        }
        arr[index]=val;
        count++;
    }
    void removeAt(int index)
    {
        if(index<0 || index>=count)
        {
            throw out_of_range("Index is out of range");
        }
        for(int i=index;i<count-1;i++)
        {
            arr[i]=arr[i+1];
        }
        count--;
    }
    T& operator[](int index)
    {
        if(index<0 || index>=count)
        {
            throw out_of_range("Index is out of range");
        }
        return arr[index];
    }
    const T& operator[](int index) const
    {
        if(index<0 || index>=count)
        {
            throw out_of_range("Index is out of range");
        }
        return arr[index];
    }
    T& back()
    {
        if(isEmpty())
        {
            throw runtime_error("The array is empty");
        }
        return arr[count-1];
    }
    int indexOf(const T& val) const
    {
        for(int i=0;i<count;i++)
        {
            if(arr[i]==val)
            {
                return i;
            }
        }
        return -1;
    }
    bool isEmpty() const
    {
        return count==0;
    }
    int size() const
    {
        return count;
    }
    void clear()
    {
        count=0;
    }
    T* begin()
    {
        return arr;
    }
    T* end()
    {
        return arr+count;
    }
    void display() const
    {
        if(isEmpty())
        {
            cout<<"Array is empty"<<endl;
            return;
        }
        for(int i=0;i<count;i++)
        {
            cout<<arr[i]<<" ";
        }
        cout<<endl;
    }
};
