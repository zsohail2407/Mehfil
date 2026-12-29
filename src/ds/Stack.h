#pragma once

template <typename T>
class Stack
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
    int count;

    // order same rakhne ke liye har node end par lagao
    void copyFrom(const Stack& other)
    {
        Node* temp=other.head;
        Node* last=nullptr;
        while (temp!=nullptr)
        {
            Node* newNode=new Node(temp->data);
            if (last==nullptr)
            {
                head=newNode;
            }
            else
            {
                last->next=newNode;
            }
            last=newNode;
            count++;
            temp=temp->next;
        }
    }

public:
    Stack()
    {
        head=nullptr;
        count=0;
    }

    Stack(const Stack& other)
    {
        head=nullptr;
        count=0;
        copyFrom(other);
    }

    Stack& operator=(const Stack& other)
    {
        if (this!=&other)
        {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    ~Stack()
    {
        clear();
    }

    void push(const T& value)
    {
        Node* newNode=new Node(value);
        newNode->next=head;
        head=newNode;
        count++;
    }

    //returns false if stack is empty
    bool pop()
    {
        if (head==nullptr)
        {
            return false;
        }
        Node* temp=head;
        head=head->next;
        delete temp;
        count--;
        return true;
    }

    // returns nullptr if stack is empty
    T* top()
    {
        if (head==nullptr)
        {
            return nullptr;
        }
        return &head->data;
    }

    const T* top() const
    {
        if (head==nullptr)
        {
            return nullptr;
        }
        return &head->data;
    }

    void clear()
    {
        while (head!=nullptr)
        {
            pop();
        }
    }

    int size() const
    {
        return count;
    }

    bool isEmpty() const
    {
        return head==nullptr;
    }
};
