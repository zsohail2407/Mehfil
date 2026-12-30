#pragma once

template <typename T>
class CircularLinkedList
{
private:
    struct Node
    {
        T data;
        Node* next;

        Node(const T& d)
        {
            data=d;
            next=nullptr;
        }
    };

    Node* tail;
    Node* current;
    int count;

public:
    CircularLinkedList()
    {
        tail=nullptr;
        current=nullptr;
        count=0;
    }

    CircularLinkedList(const CircularLinkedList& other)
    {
        tail=nullptr;
        current=nullptr;
        count=0;
        Node* temp=other.tail;
        for (int i=0; i<other.count; i++)
        {
            temp=temp->next;
            insert(temp->data);
            if (temp==other.current)
            {
                current=tail;
            }
        }
    }

    CircularLinkedList& operator=(const CircularLinkedList& other)
    {
        if (this!=&other)
        {
            clear();
            Node* temp=other.tail;
            for (int i=0; i<other.count; i++)
            {
                temp=temp->next;
                insert(temp->data);
                if (temp==other.current)
                {
                    current=tail;
                }
            }
        }
        return *this;
    }

    ~CircularLinkedList()
    {
        clear();
    }

    void insert(const T& value)
    {
        Node* newNode=new Node(value);
        if (tail==nullptr)
        {
            newNode->next=newNode;
            current=newNode;
        }
        else
        {
            newNode->next=tail->next;
            tail->next=newNode;
        }
        tail=newNode;
        count++;
    }

    bool remove(const T& value)
    {
        Node* prev=tail;
        for (int i=0; i<count; i++)
        {
            Node* temp=prev->next;
            if (temp->data==value)
            {
                if (count==1)
                {
                    tail=nullptr;
                    current=nullptr;
                }
                else
                {
                    prev->next=temp->next;
                    if (temp==tail)
                    {
                        tail=prev;
                    }
                    if (temp==current)
                    {
                        current=temp->next;
                    }
                }
                delete temp;
                count--;
                return true;
            }
            prev=temp;
        }
        return false;
    }

    T* getCurrent()
    {
        if (current==nullptr)
        {
            return nullptr;
        }
        return &current->data;
    }

    const T* getCurrent() const
    {
        if (current==nullptr)
        {
            return nullptr;
        }
        return &current->data;
    }

    bool setCurrent(const T& value)
    {
        Node* temp=tail;
        for (int i=0; i<count; i++)
        {
            temp=temp->next;
            if (temp->data==value)
            {
                current=temp;
                return true;
            }
        }
        return false;
    }

    void moveNext()
    {
        if (current!=nullptr)
        {
            current=current->next;
        }
    }

    void clear()
    {
        for (int i=0; i<count; i++)
        {
            Node* temp=tail->next;
            tail->next=temp->next;
            delete temp;
        }
        tail=nullptr;
        current=nullptr;
        count=0;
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
