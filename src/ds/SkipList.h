#pragma once
#include <cstdlib>
#include "ds/DynamicArray.h"
using namespace std;

template <typename T>
class SkipList
{
private:
    static const int LEVELS=16;

    struct Node
    {
        long long key;
        T value;
        Node* next[LEVELS];

        Node()
        {
            key=0;
            for(int i=0;i<LEVELS;i++)
            {
                next[i]=nullptr;
            }
        }
    };

    Node* head;
    int count;

    int randomLevel()
    {
        int level=1;
        while(level<LEVELS && rand()%2==0)
        {
            level++;
        }
        return level;
    }

    void copyAll(const SkipList& other)
    {
        Node* temp=other.head->next[0];
        while(temp!=nullptr)
        {
            insert(temp->key, temp->value);
            temp=temp->next[0];
        }
    }

public:
    SkipList()
    {
        head=new Node();
        count=0;
    }

    SkipList(const SkipList& other)
    {
        head=new Node();
        count=0;
        copyAll(other);
    }

    SkipList& operator=(const SkipList& other)
    {
        if(this!=&other)
        {
            clear();
            copyAll(other);
        }
        return *this;
    }

    ~SkipList()
    {
        clear();
        delete head;
    }

    void insert(long long key, const T& value)
    {
        Node* node=new Node();
        node->key=key;
        node->value=value;
        int level=randomLevel();

        Node* temp=head;
        for(int i=LEVELS-1;i>=0;i--)
        {
            while(temp->next[i]!=nullptr && temp->next[i]->key<=key)
            {
                temp=temp->next[i];
            }
            if(i<level)
            {
                node->next[i]=temp->next[i];
                temp->next[i]=node;
            }
        }
        count++;
    }

    DynamicArray<T> getRange(long long from, long long to) const
    {
        Node* temp=head;
        for(int i=LEVELS-1;i>=0;i--)
        {
            while(temp->next[i]!=nullptr && temp->next[i]->key<from)
            {
                temp=temp->next[i];
            }
        }
        temp=temp->next[0];

        DynamicArray<T> list;
        while(temp!=nullptr && temp->key<=to)
        {
            list.pushBack(temp->value);
            temp=temp->next[0];
        }
        return list;
    }

    void clear()
    {
        Node* temp=head->next[0];
        while(temp!=nullptr)
        {
            Node* next=temp->next[0];
            delete temp;
            temp=next;
        }
        for(int i=0;i<LEVELS;i++)
        {
            head->next[i]=nullptr;
        }
        count=0;
    }

    int size() const
    {
        return count;
    }
};
