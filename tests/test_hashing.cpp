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
