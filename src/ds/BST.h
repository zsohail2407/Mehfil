#pragma once
#include <iostream>
#include <string>
#include "ds/DynamicArray.h"
using namespace std;

class BST
{
private:
    struct Node
    {
        string key;
        int placeId;
        Node* left;
        Node* right;
        Node(string k, int id)
        {
            key=k;
            placeId=id;
            left=nullptr;
            right=nullptr;
        }
    };
    Node* root;
    int count;
    string toLower(string text) const
    {
        int n=text.length();
        for(int i=0;i<n;i++)
        {
            if(text[i]>='A' && text[i]<='Z')
            {
                text[i]=text[i]-'A'+'a';
            }
        }
        return text;
    }
    void prefixNode(Node* node, const string& prefix, DynamicArray<int>& result, int limit) const
    {
        if(node==nullptr || result.size()>=limit)
        {
            return;
        }
        string start=node->key.substr(0,prefix.length());
        if(prefix<start)
        {
            prefixNode(node->left,prefix,result,limit);
        }
        else if(prefix>start)
        {
            prefixNode(node->right,prefix,result,limit);
        }
        else
        {
            prefixNode(node->left,prefix,result,limit);
            if(result.size()<limit)
            {
                result.pushBack(node->placeId);
            }
            prefixNode(node->right,prefix,result,limit);
        }
    }
    void printNode(Node* node) const
    {
        if(node==nullptr)
        {
            return;
        }
        printNode(node->left);
        cout<<node->key<<"("<<node->placeId<<") ";
        printNode(node->right);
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
    BST()
    {
        root=nullptr;
        count=0;
    }
    ~BST()
    {
        clear();
    }
    void insert(string name, int placeId)
    {
        string key=toLower(name);
        Node* temp=new Node(key,placeId);
        count++;
        if(root==nullptr)
        {
            root=temp;
            return;
        }
        Node* current=root;
        while(true)
        {
            if(key<current->key)
            {
                if(current->left==nullptr)
                {
                    current->left=temp;
                    return;
                }
                current=current->left;
            }
            else
            {
                if(current->right==nullptr)
                {
                    current->right=temp;
                    return;
                }
                current=current->right;
            }
        }
    }
    int find(string name) const
    {
        string key=toLower(name);
        Node* current=root;
        while(current!=nullptr)
        {
            if(key==current->key)
            {
                return current->placeId;
            }
            if(key<current->key)
            {
                current=current->left;
            }
            else
            {
                current=current->right;
            }
        }
        return -1;
    }
    DynamicArray<int> prefixSearch(string prefix, int limit) const
    {
        DynamicArray<int> result;
        prefixNode(root,toLower(prefix),result,limit);
        return result;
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
