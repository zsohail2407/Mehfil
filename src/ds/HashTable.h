#pragma once

#include <string>
using std::string;

template <typename K, typename V>
class HashTable
{
private:
    struct Node
    {
        K key;
        V value;
        Node* next;

        Node(const K& k, const V& v)
        {
            key=k;
            value=v;
            next=nullptr;
        }
    };

    Node** table;
    int capacity;
    int count;

    // string ko number mein convert karna
    unsigned long long hashKey(const string& key) const
    {
        unsigned long long sum=0;
        for (int i=0; i<(int)key.length(); i++)
        {
            sum=sum*31+(unsigned char)key[i];
        }
        return sum;
    }

    unsigned long long hashKey(unsigned long long key) const
    {
        return key;
    }

    int getIndex(const K& key) const
    {
        return hashKey(key)%capacity;
    }

    void makeTable(int size)
    {
        capacity=size;
        table=new Node*[capacity];
        for (int i=0; i<capacity; i++)
        {
            table[i]=nullptr;
        }
    }

    Node* findNode(const K& key) const
    {
        Node* temp=table[getIndex(key)];
        while (temp!=nullptr)
        {
            if (temp->key==key)
            {
                return temp;
            }
            temp=temp->next;
        }
        return nullptr;
    }

    void copyFrom(const HashTable& other)
    {
        for (int i=0; i<other.capacity; i++)
        {
            Node* temp=other.table[i];
            while (temp!=nullptr)
            {
                insert(temp->key, temp->value);
                temp=temp->next;
            }
        }
    }

    //table bhar jaye to size barha do
    void grow()
    {
        Node** oldTable=table;
        int oldCapacity=capacity;

        makeTable(oldCapacity*2+1);

        for (int i=0; i<oldCapacity; i++)
        {
            Node* temp=oldTable[i];
            while (temp!=nullptr)
            {
                Node* nextNode=temp->next;
                //capacity change hui hai, is liye index dobara nikalna hai
                int index=getIndex(temp->key);
                temp->next=table[index];
                table[index]=temp;
                temp=nextNode;
            }
        }
        delete[] oldTable;
    }

public:
    HashTable()
    {
        count=0;
        makeTable(11);
    }

    HashTable(const HashTable& other)
    {
        count=0;
        makeTable(11);
        copyFrom(other);
    }

    HashTable& operator=(const HashTable& other)
    {
        if (this!=&other)
        {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    ~HashTable()
    {
        clear();
        delete[] table;
    }

    // returns false if key pehle se thi (value update ho jati hai)
    bool insert(const K& key, const V& value)
    {
        Node* old=findNode(key);
        if (old!=nullptr)
        {
            old->value=value;
            return false;
        }

        // add at start of the list
        int index=getIndex(key);
        Node* newNode=new Node(key, value);
        newNode->next=table[index];
        table[index]=newNode;
        count++;

        if (count>capacity*0.75)
        {
            grow();
        }
        return true;
    }

    // returns nullptr if not found
    V* find(const K& key)
    {
        Node* temp=findNode(key);
        if (temp==nullptr)
        {
            return nullptr;
        }
        return &temp->value;
    }

    const V* find(const K& key) const
    {
        Node* temp=findNode(key);
        if (temp==nullptr)
        {
            return nullptr;
        }
        return &temp->value;
    }

    bool contains(const K& key) const
    {
        return findNode(key)!=nullptr;
    }

    bool remove(const K& key)
    {
        int index=getIndex(key);
        Node* temp=table[index];
        Node* prev=nullptr;

        while (temp!=nullptr)
        {
            if (temp->key==key)
            {
                if (prev==nullptr)
                {
                    table[index]=temp->next;
                }
                else
                {
                    prev->next=temp->next;
                }
                delete temp;
                count--;
                return true;
            }
            prev=temp;
            temp=temp->next;
        }
        return false;
    }

    void clear()
    {
        for (int i=0; i<capacity; i++)
        {
            Node* temp=table[i];
            while (temp!=nullptr)
            {
                Node* nextNode=temp->next;
                delete temp;
                temp=nextNode;
            }
            table[i]=nullptr;
        }
        count=0;
    }

    // har item par function chalao
    template <typename Func>
    void forEach(Func func) const
    {
        for (int i=0; i<capacity; i++)
        {
            const Node* temp=table[i];
            while (temp!=nullptr)
            {
                func(temp->key, temp->value);
                temp=temp->next;
            }
        }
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
