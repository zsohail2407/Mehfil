#pragma once

#include <string>
#include "ds/Heap.h"
using std::string;

class Huffman
{
private:
    struct Node
    {
        unsigned char letter;
        long long freq;
        Node* left;
        Node* right;

        Node(unsigned char l, long long f)
        {
            letter=l;
            freq=f;
            left=nullptr;
            right=nullptr;
        }
    };

    static const int LETTERS=256;
    static const int HEADER_SIZE=LETTERS*4;

    bool isLeaf(Node* node) const
    {
        return node->left==nullptr && node->right==nullptr;
    }

    Node* buildTree(const unsigned int freq[]) const
    {
        Heap<Node*> heap;
        for (int i=0; i<LETTERS; i++)
        {
            if (freq[i]>0)
            {
                heap.push(new Node((unsigned char)i, freq[i]), freq[i]);
            }
        }
        if (heap.isEmpty())
        {
            return nullptr;
        }

        while (heap.size()>1)
        {
            Node* first=heap.top();
            heap.pop();
            Node* second=heap.top();
            heap.pop();

            Node* parent=new Node(0, first->freq+second->freq);
            parent->left=first;
            parent->right=second;
            heap.push(parent, parent->freq);
        }
        return heap.top();
    }

    void makeCodes(Node* node, const string& code, string codes[]) const
    {
        if (isLeaf(node))
        {
            codes[node->letter]=code;
            return;
        }
        makeCodes(node->left, code+"0", codes);
        makeCodes(node->right, code+"1", codes);
    }

    void deleteTree(Node* node) const
    {
        if (node==nullptr)
        {
            return;
        }
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    string compress(const string& text) const
    {
        if (text.empty())
        {
            return "";
        }

        unsigned int freq[LETTERS]={0};
        for (size_t i=0; i<text.length(); i++)
        {
            freq[(unsigned char)text[i]]++;
        }

        string data="";
        for (int i=0; i<LETTERS; i++)
        {
            unsigned int num=freq[i];
            for (int j=0; j<4; j++)
            {
                data+=(char)(num%256);
                num=num/256;
            }
        }

        Node* root=buildTree(freq);
        string codes[LETTERS];
        makeCodes(root, "", codes);
        if (isLeaf(root))
        {
            codes[root->letter]="0";
        }
        deleteTree(root);

        string bits="";
        for (size_t i=0; i<text.length(); i++)
        {
            bits+=codes[(unsigned char)text[i]];
        }
        while (bits.length()%8!=0)
        {
            bits+="0";
        }

        for (size_t i=0; i<bits.length(); i=i+8)
        {
            int byte=0;
            for (int j=0; j<8; j++)
            {
                byte=byte*2+(bits[i+j]-'0');
            }
            data+=(char)byte;
        }
        return data;
    }

    bool decompress(const string& data, string& text) const
    {
        text="";
        if (data.empty())
        {
            return true;
        }
        if (data.length()<HEADER_SIZE)
        {
            return false;
        }

        unsigned int freq[LETTERS]={0};
        for (int i=0; i<LETTERS; i++)
        {
            for (int j=3; j>=0; j--)
            {
                freq[i]=freq[i]*256+(unsigned char)data[i*4+j];
            }
        }

        string bits="";
        for (size_t i=HEADER_SIZE; i<data.length(); i++)
        {
            int byte=(unsigned char)data[i];
            string part="";
            for (int j=0; j<8; j++)
            {
                part=(char)('0'+byte%2)+part;
                byte=byte/2;
            }
            bits+=part;
        }

        Node* root=buildTree(freq);
        if (root==nullptr)
        {
            return false;
        }

        size_t total=(size_t)root->freq;
        if (total>bits.length())
        {
            deleteTree(root);
            return false;
        }
        if (isLeaf(root))
        {
            text=string(total, (char)root->letter);
            deleteTree(root);
            return true;
        }

        Node* temp=root;
        for (size_t i=0; i<bits.length() && text.length()<total; i++)
        {
            if (bits[i]=='1')
            {
                temp=temp->right;
            }
            else
            {
                temp=temp->left;
            }
            if (isLeaf(temp))
            {
                text+=(char)temp->letter;
                temp=root;
            }
        }
        deleteTree(root);

        if (text.length()<total)
        {
            text="";
            return false;
        }
        return true;
    }
};
