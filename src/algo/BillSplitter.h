#pragma once
#include "ds/DynamicArray.h"
#include "models/Expense.h"
using namespace std;

struct BillItem
{
    int price;
    DynamicArray<int> users;
};

class BillSplitter
{
private:
    void addShare(Expense& e, int userId, int amount)
    {
        for(int i=0;i<e.shareCount;i++)
        {
            if(e.shareUsers[i]==userId)
            {
                e.shares[i]+=amount;
                return;
            }
        }
        if(e.shareCount<MAX_MEMBERS)
        {
            e.shareUsers[e.shareCount]=userId;
            e.shares[e.shareCount]=amount;
            e.shareCount++;
        }
    }

    void divide(Expense& e, int amount, DynamicArray<int>& users)
    {
        int each=amount/users.size();
        int left=amount%users.size();
        for(int i=0;i<users.size();i++)
        {
            if(i<left)
            {
                addShare(e, users[i], each+1);
            }
            else
            {
                addShare(e, users[i], each);
            }
        }
    }

public:
    void splitEqual(Expense& e, int total, DynamicArray<int>& present)
    {
        e.shareCount=0;
        e.amount=total;
        divide(e, total, present);
    }

    void splitItems(Expense& e, DynamicArray<BillItem>& items, int taxAndTip)
    {
        e.shareCount=0;
        int total=0;
        for(int i=0;i<items.size();i++)
        {
            total+=items[i].price;
            divide(e, items[i].price, items[i].users);
        }

        int left=taxAndTip;
        for(int i=0;i<e.shareCount;i++)
        {
            int tax=(long long)e.shares[i]*taxAndTip/total;
            e.shares[i]+=tax;
            left-=tax;
        }
        for(int i=0;i<left;i++)
        {
            e.shares[i]++;
        }
        e.amount=total+taxAndTip;
    }
};
