#pragma once

template <typename T>
class LinkedList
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

    Node* head;
    Node* tail;
    int count;

public:
    LinkedList()
    {
        head=nullptr;
        tail=nullptr;
        count=0;
    }

    LinkedList(const LinkedList& other)
    {
        head=nullptr;
        tail=nullptr;
        count=0;
        Node* temp=other.head;
        while (temp!=nullptr)
        {
            insertEnd(temp->data);
            temp=temp->next;
        }
    }

    LinkedList& operator=(const LinkedList& other)
    {
        if (this!=&other)
        {
            clear();
            Node* temp=other.head;
            while (temp!=nullptr)
            {
                insertEnd(temp->data);
                temp=temp->next;
            }
        }
        return *this;
    }

    ~LinkedList()
    {
        clear();
    }

    void insertFront(const T& value)
    {
        Node* newNode=new Node(value);
        newNode->next=head;
        head=newNode;
        if (tail==nullptr)
        {
            tail=newNode;
        }
        count++;
    }

    void insertEnd(const T& value)
    {
        Node* newNode=new Node(value);
        if (head==nullptr)
        {
            head=newNode;
        }
        else
        {
            tail->next=newNode;
        }
        tail=newNode;
        count++;
    }

    bool removeFront()
    {
        if (head==nullptr)
        {
            return false;
        }
        Node* temp=head;
        head=head->next;
        if (head==nullptr)
        {
            tail=nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    bool remove(const T& value)
    {
        Node* temp=head;
        Node* prev=nullptr;
        while (temp!=nullptr)
        {
            if (temp->data==value)
            {
                if (prev==nullptr)
                {
                    return removeFront();
                }
                prev->next=temp->next;
                if (temp==tail)
                {
                    tail=prev;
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

    bool contains(const T& value) const
    {
        Node* temp=head;
        while (temp!=nullptr)
        {
            if (temp->data==value)
            {
                return true;
            }
            temp=temp->next;
        }
        return false;
    }

    T* get(int index)
    {
        if (index<0 || index>=count)
        {
            return nullptr;
        }
        Node* temp=head;
        for (int i=0; i<index; i++)
        {
            temp=temp->next;
        }
        return &temp->data;
    }

    const T* get(int index) const
    {
        if (index<0 || index>=count)
        {
            return nullptr;
        }
        Node* temp=head;
        for (int i=0; i<index; i++)
        {
            temp=temp->next;
        }
        return &temp->data;
    }

    void clear()
    {
        while (head!=nullptr)
        {
            removeFront();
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
