#include "TestFramework.h"
#include "ds/Huffman.h"
#include "ds/SkipList.h"
#include "ds/CategoryTree.h"

void testHuffman()
{
    cout<<"huffman"<<endl;
    Huffman h;
    string result;
    h.decompress(h.compress("mehfil"), result);
    check(result=="mehfil", "text comes back the same");
    h.decompress(h.compress("aaaa"), result);
    check(result=="aaaa", "only one letter");

    string chat;
    for (int i=0; i<300; i++)
    {
        chat+="kahan milna hai aaj? ";
    }
    string data=h.compress(chat);
    h.decompress(data, result);
    check(result==chat, "long chat comes back the same");
    check(data.length()<chat.length(), "long chat gets smaller");
    check(!h.decompress("abc", result), "wrong data is refused");
    cout<<endl;
}

void testSkipList()
{
    cout<<"skip list"<<endl;
    SkipList<int> list;
    for(int i=0;i<200;i++)
    {
        int key=(i*37)%200;
        list.insert(key, key);
    }
    DynamicArray<int> all=list.getRange(0, 199);
    bool sorted=all.size()==200;
    for(int i=0;i<all.size();i++)
    {
        if(all[i]!=i)
        {
            sorted=false;
        }
    }
    check(sorted, "200 keys are in order");
    DynamicArray<int> some=list.getRange(50, 59);
    check(some.size()==10 && some[0]==50 && some[9]==59, "range");
    check(list.getRange(300, 400).size()==0, "empty range");
    list.insert(50, 999);
    check(list.getRange(50, 50).size()==2, "same key twice");
    cout<<endl;
}

void testCategoryTree()
{
    cout<<"category tree"<<endl;
    CategoryTree tree;
    tree.add(1, 0, "Food");
    tree.add(2, 1, "Cafe");
    tree.add(3, 1, "Dessert");
    tree.add(4, 0, "Travel");
    check(!tree.add(2, 0, "Cafe") && !tree.add(9, 50, "Games"), "same id or missing parent is refused");
    tree.addAmount(2, 300);
    tree.addAmount(3, 200);
    tree.addAmount(1, 50);
    tree.addAmount(4, 100);
    CategoryTree copy=tree;
    tree.addUp();
    DynamicArray<Category> all=tree.getList();
    check(all.size()==5 && all[2].name=="Cafe" && all[2].depth==2, "list has parents first");
    check(all[1].total==550 && all[0].total==650, "totals are added up");
    check(copy.getList()[0].total==0, "copy does not change");
    cout<<endl;
}
