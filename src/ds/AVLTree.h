#pragma once
#include <iostream>
#include "ds/DynamicArray.h"
using namespace std;

class AVLTree
{
private:
    struct Node
    {
        double rating;
        int placeId;
        int height;
        Node* left;
        Node* right;
        Node(double r, int id)
        {
            rating=r;
            placeId=id;
            height=1;
            left=nullptr;
            right=nullptr;
        }
    };
    Node* root;
    int count;
    int getHeight(Node* node) const
    {
        if(node==nullptr)
        {
            return 0;
        }
        return node->height;
    }
    void updateHeight(Node* node)
    {
        int a=getHeight(node->left);
        int aa=getHeight(node->right);
        if(a>aa)
        {
            node->height=a+1;
        }
        else
        {
            node->height=aa+1;
        }
    }
    int balanceOf(Node* node) const
    {
        return getHeight(node->left)-getHeight(node->right);
    }
    Node* rotateRight(Node* node)
    {
        Node* a=node->left;
        Node* temp=a->right;
        a->right=node;
        node->left=temp;
        updateHeight(node);
        updateHeight(a);
        return a;
    }
    Node* rotateLeft(Node* node)
    {
        Node* a=node->right;
        Node* temp=a->left;
        a->left=node;
        node->right=temp;
        updateHeight(node);
        updateHeight(a);
        return a;
    }
    Node* balance(Node* node)
    {
        updateHeight(node);
        int b=balanceOf(node);
        if(b>1)
        {
            if(balanceOf(node->left)<0)
            {
                node->left=rotateLeft(node->left);
            }
            return rotateRight(node);
        }
        if(b<-1)
        {
            if(balanceOf(node->right)>0)
            {
                node->right=rotateRight(node->right);
            }
            return rotateLeft(node);
        }
        return node;
    }
    bool isLess(double rating, int placeId, Node* node) const
    {
        if(rating!=node->rating)
        {
            return rating<node->rating;
        }
        return placeId<node->placeId;
    }
    Node* insertNode(Node* node, double rating, int placeId)
    {
        if(node==nullptr)
        {
            count++;
            return new Node(rating,placeId);
        }
        if(isLess(rating,placeId,node))
        {
            node->left=insertNode(node->left,rating,placeId);
        }
        else
        {
            node->right=insertNode(node->right,rating,placeId);
        }
        return balance(node);
    }
    Node* removeNode(Node* node, double rating, int placeId)
    {
        if(node==nullptr)
        {
            return nullptr;
        }
        if(rating==node->rating && placeId==node->placeId)
        {
            if(node->left==nullptr || node->right==nullptr)
            {
                Node* temp=node->left;
                if(temp==nullptr)
                {
                    temp=node->right;
                }
                delete node;
                count--;
                return temp;
            }
            Node* aa=node->right;
            while(aa->left!=nullptr)
            {
                aa=aa->left;
            }
            node->rating=aa->rating;
            node->placeId=aa->placeId;
            node->right=removeNode(node->right,aa->rating,aa->placeId);
            return balance(node);
        }
        if(isLess(rating,placeId,node))
        {
            node->left=removeNode(node->left,rating,placeId);
        }
        else
        {
            node->right=removeNode(node->right,rating,placeId);
        }
        return balance(node);
    }
    void collectTop(Node* node, int n, DynamicArray<int>& result) const
    {
        if(node==nullptr || result.size()>=n)
        {
            return;
        }
        collectTop(node->right,n,result);
        if(result.size()<n)
        {
            result.pushBack(node->placeId);
        }
        collectTop(node->left,n,result);
    }
    void printNode(Node* node) const
    {
        if(node==nullptr)
        {
            return;
        }
        printNode(node->right);
        cout<<node->placeId<<"("<<node->rating<<") ";
        printNode(node->left);
    }
    void destroy(Node* node)
    {
        if(node==nullptr)
        {
            return;
        }
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
public:
    AVLTree()
    {
        root=nullptr;
        count=0;
    }
    ~AVLTree()
    {
        clear();
    }
    void insert(double rating, int placeId)
    {
        root=insertNode(root,rating,placeId);
    }
    void remove(double rating, int placeId)
    {
        root=removeNode(root,rating,placeId);
    }
    DynamicArray<int> topN(int n) const
    {
        DynamicArray<int> result;
        collectTop(root,n,result);
        return result;
    }
    int height() const
    {
        return getHeight(root);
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
        destroy(root);
        root=nullptr;
        count=0;
    }
    void display() const
    {
        if(isEmpty())
        {
            cout<<"Tree is empty"<<endl;
            return;
        }
        printNode(root);
        cout<<endl;
    }
};
