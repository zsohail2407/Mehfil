#pragma once
#include "ds/DynamicArray.h"
#include "ds/Heap.h"
using namespace std;

struct Balance
{
    int userId;
    long long amount;
};

struct Transfer
{
    int from;
    int to;
    long long amount;
};

class SettleUp
{
public:
    DynamicArray<Transfer> settle(const DynamicArray<Balance>& balances)
    {
        Heap<int> owed(false);
        Heap<int> owes(false);
        for(int i=0;i<balances.size();i++)
        {
            if(balances[i].amount>0)
            {
                owed.push(balances[i].userId, balances[i].amount);
            }
            if(balances[i].amount<0)
            {
                owes.push(balances[i].userId, -balances[i].amount);
            }
        }

        DynamicArray<Transfer> transfers;
        while(!owed.isEmpty() && !owes.isEmpty())
        {
            int to=owed.top();
            int from=owes.top();
            long long toAmount=owed.topPriority();
            long long fromAmount=owes.topPriority();
            owed.pop();
            owes.pop();

            long long amount=toAmount;
            if(fromAmount<toAmount)
            {
                amount=fromAmount;
            }
            Transfer t;
            t.from=from;
            t.to=to;
            t.amount=amount;
            transfers.pushBack(t);

            if(toAmount>amount)
            {
                owed.push(to, toAmount-amount);
            }
            if(fromAmount>amount)
            {
                owes.push(from, fromAmount-amount);
            }
        }
        return transfers;
    }
};
