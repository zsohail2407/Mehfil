#include "TestFramework.h"
#include "ds/HashTable.h"

void testHashTable()
{
    std::cout<<"Hash table\n";

    HashTable<std::string, int> users;
    check(users.isEmpty(), "new table is empty");
    check(users.find("zainab")==nullptr, "find in empty table");

    check(users.insert("zainab", 5), "insert new key");
    check(users.insert("zoha", 2), "insert second key");
    check(!users.insert("zainab", 9), "insert same key again");
    int* id=users.find("zainab");
    check(id!=nullptr && *id==9, "value got updated");
    check(users.size()==2, "size is 2");

    check(users.remove("zoha"), "remove a key");
    check(!users.contains("zoha"), "removed key is gone");
    check(!users.remove("zoha"), "remove missing key");
    check(users.size()==1, "size is 1 after remove");

    // 0, 11, 22 sab index 0 par jate hain
    HashTable<int, int> chain;
    chain.insert(0, 1);
    chain.insert(11, 2);
    chain.insert(22, 3);
    check(chain.remove(11), "remove from middle of chain");
    check(chain.contains(0) && chain.contains(22), "rest of chain is still there");
    check(chain.remove(22) && chain.contains(0), "remove first in chain");

    //itne items ke liye table ko grow karna parega
    HashTable<int, int> big;
    for (int i=0; i<1000; i++)
    {
        big.insert(i*7, i);
    }
    bool allFound=true;
    for (int i=0; i<1000; i++)
    {
        int* value=big.find(i*7);
        if (value==nullptr || *value!=i)
        {
            allFound=false;
        }
    }
    check(big.size()==1000, "size is 1000");
    check(allFound, "all items found after growing");

    int sum=0;
    big.forEach([&sum](int key, int) { sum=sum+key; });
    check(sum==3496500, "forEach visits every item");

    HashTable<int, int> copy(big);
    copy.remove(7);
    check(!copy.contains(7) && big.contains(7), "copy is separate");

    HashTable<int, int> other;
    other.insert(5000, 1);
    other=big;
    other.remove(14);
    check(other.size()==999 && !other.contains(5000), "assignment replaces old items");
    check(big.contains(14), "assigned table is separate");

    big.clear();
    check(big.isEmpty() && !big.contains(7), "clear");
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
