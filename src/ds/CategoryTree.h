#pragma once
#include <string>
#include "ds/DynamicArray.h"
using namespace std;

struct Category
{
    int id;
    string name;
    int depth;
    long long total;
};

class CategoryTree
{
private:
    struct Node
    {
        Category data;
        DynamicArray<Node*> children;
    };

    Node* root;

    Node* makeNode(int id, string name, int depth)
    {
        Node* node=new Node();
        node->data.id=id;
        node->data.name=name;
        node->data.depth=depth;
        node->data.total=0;
        return node;
    }

    Node* find(Node* node, int id)
    {
        if(node->data.id==id)
        {
            return node;
        }
        for(int i=0;i<node->children.size();i++)
        {
            Node* found=find(node->children[i], id);
            if(found!=nullptr)
            {
                return found;
            }
        }
        return nullptr;
    }

    long long postorder(Node* node)
    {
        for(int i=0;i<node->children.size();i++)
        {
            node->data.total+=postorder(node->children[i]);
        }
        return node->data.total;
    }

    void preorder(Node* node, DynamicArray<Category>& list)
    {
        list.pushBack(node->data);
        for(int i=0;i<node->children.size();i++)
        {
            preorder(node->children[i], list);
        }
    }

    Node* copyNode(Node* node)
    {
        Node* copy=new Node();
        copy->data=node->data;
        for(int i=0;i<node->children.size();i++)
        {
            copy->children.pushBack(copyNode(node->children[i]));
        }
        return copy;
    }

    void deleteNode(Node* node)
    {
        for(int i=0;i<node->children.size();i++)
        {
            deleteNode(node->children[i]);
        }
        delete node;
    }

public:
    CategoryTree()
    {
        root=makeNode(0, "All", 0);
    }

    CategoryTree(const CategoryTree& other)
    {
        root=copyNode(other.root);
    }

    CategoryTree& operator=(const CategoryTree& other)
    {
        if(this!=&other)
        {
            deleteNode(root);
            root=copyNode(other.root);
        }
        return *this;
    }

    ~CategoryTree()
    {
        deleteNode(root);
    }

    bool add(int id, int parentId, string name)
    {
        Node* parent=find(root, parentId);
        if(parent==nullptr || contains(id))
        {
            return false;
        }
        parent->children.pushBack(makeNode(id, name, parent->data.depth+1));
        return true;
    }

    bool contains(int id)
    {
        return find(root, id)!=nullptr;
    }

    void addAmount(int id, long long amount)
    {
        Node* node=find(root, id);
        if(node!=nullptr)
        {
            node->data.total+=amount;
        }
    }

    void addUp()
    {
        postorder(root);
    }

    DynamicArray<Category> getList()
    {
        DynamicArray<Category> list;
        preorder(root, list);
        return list;
    }
};
