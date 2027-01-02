#pragma once
#include "algo/SettleUp.h"
#include "ds/DynamicArray.h"
#include "ds/Graph.h"
using namespace std;

struct Cycle
{
    DynamicArray<int> users;
    long long amount;
};

class DebtGraph
{
private:
    DynamicArray<int> users;
    DynamicArray<Transfer> debts;

    void addUser(int userId)
    {
        if(users.indexOf(userId)==-1)
        {
            users.pushBack(userId);
        }
    }

    int findDebt(int from, int to)
    {
        for(int i=0;i<debts.size();i++)
        {
            if(debts[i].from==from && debts[i].to==to)
            {
                return i;
            }
        }
        return -1;
    }

    Graph makeGraph(bool directed)
    {
        Graph g(users.size(), directed);
        for(int i=0;i<debts.size();i++)
        {
            g.addEdge(users.indexOf(debts[i].from), users.indexOf(debts[i].to), debts[i].amount);
        }
        return g;
    }

    void reduceDebt(int index, long long amount)
    {
        debts[index].amount-=amount;
        if(debts[index].amount==0)
        {
            debts.removeAt(index);
        }
    }

public:
    void addDebt(int from, int to, long long amount)
    {
        if(from==to || amount<=0)
        {
            return;
        }
        addUser(from);
        addUser(to);

        int opposite=findDebt(to, from);
        if(opposite!=-1)
        {
            long long old=debts[opposite].amount;
            if(amount<=old)
            {
                reduceDebt(opposite, amount);
                return;
            }
            reduceDebt(opposite, old);
            amount-=old;
        }

        int same=findDebt(from, to);
        if(same!=-1)
        {
            debts[same].amount+=amount;
            return;
        }
        Transfer t;
        t.from=from;
        t.to=to;
        t.amount=amount;
        debts.pushBack(t);
    }

    DynamicArray<Cycle> cancelCycles()
    {
        DynamicArray<Cycle> cycles;
        DynamicArray<int> path=makeGraph(true).findCycle();
        while(!path.isEmpty())
        {
            Cycle c;
            for(int i=0;i<path.size();i++)
            {
                c.users.pushBack(users[path[i]]);
            }

            int n=c.users.size();
            c.amount=debts[findDebt(c.users[n-1], c.users[0])].amount;
            for(int i=0;i<n-1;i++)
            {
                long long amount=debts[findDebt(c.users[i], c.users[i+1])].amount;
                if(amount<c.amount)
                {
                    c.amount=amount;
                }
            }
            for(int i=0;i<n;i++)
            {
                reduceDebt(findDebt(c.users[i], c.users[(i+1)%n]), c.amount);
            }
            cycles.pushBack(c);
            path=makeGraph(true).findCycle();
        }
        return cycles;
    }

    DynamicArray<Balance> getBalances()
    {
        DynamicArray<Balance> list;
        for(int i=0;i<users.size();i++)
        {
            Balance b;
            b.userId=users[i];
            b.amount=0;
            for(int j=0;j<debts.size();j++)
            {
                if(debts[j].to==users[i])
                {
                    b.amount+=debts[j].amount;
                }
                if(debts[j].from==users[i])
                {
                    b.amount-=debts[j].amount;
                }
            }
            list.pushBack(b);
        }
        return list;
    }

    DynamicArray<Transfer> getUserDebts(int userId)
    {
        DynamicArray<Transfer> list;
        int me=users.indexOf(userId);
        if(me==-1)
        {
            return list;
        }
        DynamicArray<int> steps=makeGraph(false).bfs(me);
        for(int i=0;i<users.size();i++)
        {
            if(steps[i]==1)
            {
                int index=findDebt(userId, users[i]);
                if(index==-1)
                {
                    index=findDebt(users[i], userId);
                }
                list.pushBack(debts[index]);
            }
        }
        return list;
    }
};
