#include "TestFramework.h"
#include "ds/HashTable.h"

void testHashTable()
{
    cout<<"hash table"<<endl;
    HashTable<string, int> users;
    users.insert("zainab", 5);
    users.insert("zoha", 2);
    users.insert("zainab", 9);
    check(users.size()==2, "same key is not added twice");
    check(*users.find("zainab")==9, "value got updated");
    users.remove("zoha");
    check(!users.contains("zoha"), "remove");

    HashTable<int, int> chain;
    chain.insert(0, 1);
    chain.insert(11, 2);
    chain.insert(22, 3);
    chain.remove(11);
    check(chain.contains(0) && chain.contains(22), "remove from middle of chain");

    HashTable<int, int> big;
    for (int i=0; i<100; i++)
    {
        big.insert(i*i, i);
    }
    bool found=true;
    for (int i=0; i<100; i++)
    {
        if (!big.contains(i*i))
        {
            found=false;
        }
    }
    check(found, "all items found after growing");

    HashTable<int, int> copy(big);
    copy.remove(9);
    check(big.contains(9), "copy is separate");
    cout<<endl;
}

#include <iostream>
#include "ds/BloomFilter.h"
using namespace std;

void testBloomFilter()
{
    cout<<"bloom filter"<<endl;
    BloomFilter a;
    a.add("Gulberg");
    a.add("DHA");
    cout<<a.mightContain("Gulberg")<<endl;
    cout<<a.mightContain("DHA")<<endl;
    cout<<a.mightContain("Model Town")<<endl;
    a.clear();
    cout<<a.mightContain("Gulberg")<<endl;
    cout<<endl;
}
