#pragma once
#include <string>
#include "ds/DynamicArray.h"
using namespace std;

class BloomFilter
{
private:
    DynamicArray<bool> bits;
    int size;
    int hashCount;
    unsigned long long hash1(const string& text) const
    {
        unsigned long long h=5381;
        int n=text.length();
        for(int i=0;i<n;i++)
        {
            h=h*33+text[i];
        }
        return h;
    }
    unsigned long long hash2(const string& text) const
    {
        unsigned long long h=7;
        int n=text.length();
        for(int i=0;i<n;i++)
        {
            h=h*131+text[i];
        }
        return h;
    }
    int position(const string& text, int i) const
    {
        return (hash1(text)+i*hash2(text))%size;
    }
public:
    BloomFilter()
    {
        size=1000;
        hashCount=3;
        for(int i=0;i<size;i++)
        {
            bits.pushBack(false);
        }
    }
    BloomFilter(int bitCount, int hashes)
    {
        size=bitCount;
        hashCount=hashes;
        for(int i=0;i<size;i++)
        {
            bits.pushBack(false);
        }
    }
    void add(const string& text)
    {
        for(int i=0;i<hashCount;i++)
        {
            bits[position(text,i)]=true;
        }
    }
    bool mightContain(const string& text) const
    {
        for(int i=0;i<hashCount;i++)
        {
            if(!bits[position(text,i)])
            {
                return false;
            }
        }
        return true;
    }
    void clear()
    {
        for(int i=0;i<size;i++)
        {
            bits[i]=false;
        }
    }
};
