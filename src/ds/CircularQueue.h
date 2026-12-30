#pragma once

template <typename T>
class CircularQueue
{
private:
    T* arr;
    int cap;
    int count;
    int front;

    void grow()
    {
        T* temp=new T[cap*2];
        for (int i=0; i<count; i++)
        {
            temp[i]=arr[(front+i)%cap];
        }
        delete[] arr;
        arr=temp;
        cap=cap*2;
        front=0;
    }

public:
    CircularQueue()
    {
        cap=8;
        count=0;
        front=0;
        arr=new T[cap];
    }

    CircularQueue(const CircularQueue& other)
    {
        cap=other.cap;
        count=other.count;
        front=0;
        arr=new T[cap];
        for (int i=0; i<count; i++)
        {
            arr[i]=other.arr[(other.front+i)%cap];
        }
    }

    CircularQueue& operator=(const CircularQueue& other)
    {
        if (this!=&other)
        {
            delete[] arr;
            cap=other.cap;
            count=other.count;
            front=0;
            arr=new T[cap];
            for (int i=0; i<count; i++)
            {
                arr[i]=other.arr[(other.front+i)%cap];
            }
        }
        return *this;
    }

    ~CircularQueue()
    {
        delete[] arr;
    }

    void enqueue(const T& value)
    {
        T newValue=value;
        if (count==cap)
        {
            grow();
        }
        int rear=(front+count)%cap;
        arr[rear]=newValue;
        count++;
    }

    bool dequeue()
    {
        if (count==0)
        {
            return false;
        }
        front=(front+1)%cap;
        count--;
        return true;
    }

    T* peek()
    {
        if (count==0)
        {
            return nullptr;
        }
        return &arr[front];
    }

    const T* peek() const
    {
        if (count==0)
        {
            return nullptr;
        }
        return &arr[front];
    }

    void clear()
    {
        count=0;
        front=0;
    }

    int size() const
    {
        return count;
    }

    bool isEmpty() const
    {
        return count==0;
    }
};
