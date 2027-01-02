#pragma once
#include <ctime>
#include <string>
#include "algo/DebtGraph.h"
#include "algo/SettleUp.h"
#include "ds/CircularQueue.h"
#include "ds/DynamicArray.h"
#include "ds/HashTable.h"
#include "services/ExpenseService.h"
#include "services/GroupService.h"
#include "storage/Database.h"
#include "utils/TimeUtils.h"
using namespace std;

struct Nudge
{
    int fromUser;
    int toUser;
    long long time;
};

class SettlementService
{
private:
    Database& db;
    GroupService& groups;
    ExpenseService& expenses;
    SettleUp settleUp;
    HashTable<int, CircularQueue<long long>> nudgeTimes;
    DynamicArray<Nudge> nudges;

    void updateBoth(int user1, int user2)
    {
        DynamicArray<int> ids=groups.getUserGroups(user1);
        for(int i=0;i<ids.size();i++)
        {
            if(groups.isMember(ids[i], user2))
            {
                db.updates.changed(ids[i]);
            }
        }
    }

    void addBalance(DynamicArray<Balance>& list, int userId, long long amount)
    {
        for(int i=0;i<list.size();i++)
        {
            if(list[i].userId==userId)
            {
                list[i].amount+=amount;
                return;
            }
        }
        Balance b;
        b.userId=userId;
        b.amount=amount;
        list.pushBack(b);
    }

    DebtGraph makeDebts(int groupId)
    {
        DebtGraph debts;
        DynamicArray<Expense> all=expenses.getGroupExpenses(groupId);
        for(int i=0;i<all.size();i++)
        {
            for(int j=0;j<all[i].shareCount;j++)
            {
                debts.addDebt(all[i].shareUsers[j], all[i].payerId, all[i].shares[j]);
            }
        }
        for(int i=0;i<db.payments.size();i++)
        {
            Payment& p=db.payments[i];
            if(p.groupId==groupId && p.confirmed)
            {
                debts.addDebt(p.toUser, p.fromUser, p.amount);
            }
        }
        return debts;
    }

    string savePayment(int fromUser, int toUser, int groupId, int amount, bool confirmed)
    {
        Payment p={};
        p.id=db.payments.size()+1;
        p.fromUser=fromUser;
        p.toUser=toUser;
        p.groupId=groupId;
        p.amount=amount;
        p.time=time(0);
        p.confirmed=confirmed;
        if(!db.paymentFile.add(p))
        {
            return "Could not save the payment";
        }
        db.payments.pushBack(p);
        return "";
    }

    string payAllGroups(int fromUser, int toUser, int amount)
    {
        int firstGroup=0;
        long long left=amount;
        DynamicArray<Transfer> mine;
        DynamicArray<int> mineGroups;
        DynamicArray<int> ids=groups.getUserGroups(fromUser);
        for(int i=0;i<ids.size();i++)
        {
            if(!groups.isMember(ids[i], toUser))
            {
                continue;
            }
            if(firstGroup==0)
            {
                firstGroup=ids[i];
            }
            DynamicArray<Transfer> transfers=getTransfers(ids[i]);
            for(int j=0;j<transfers.size();j++)
            {
                Transfer t=transfers[j];
                if(t.from==fromUser && t.to==toUser)
                {
                    mine.pushBack(t);
                    mineGroups.pushBack(ids[i]);
                }
                if(t.from==toUser && t.to==fromUser)
                {
                    string error=savePayment(toUser, fromUser, ids[i], (int)t.amount, true);
                    if(error!="")
                    {
                        return error;
                    }
                    left+=t.amount;
                }
            }
        }
        if(firstGroup==0)
        {
            return "You are not in a group together anymore";
        }

        for(int i=0;i<mine.size() && left>0;i++)
        {
            long long part=mine[i].amount;
            if(left<part)
            {
                part=left;
            }
            string error=savePayment(fromUser, toUser, mineGroups[i], (int)part, true);
            if(error!="")
            {
                return error;
            }
            left-=part;
        }
        if(left>0)
        {
            return savePayment(fromUser, toUser, firstGroup, (int)left, true);
        }
        return "";
    }

public:
    SettlementService(Database& database, GroupService& groupService, ExpenseService& expenseService) : db(database), groups(groupService), expenses(expenseService)
    {
    }

    DynamicArray<Balance> getBalances(int groupId, long long until=LAST_DATE)
    {
        DynamicArray<Balance> list;
        Group* g=groups.getGroup(groupId);
        for(int i=0;i<g->memberCount;i++)
        {
            addBalance(list, g->members[i], 0);
        }

        DynamicArray<Expense> all=expenses.getExpensesBetween(groupId, 0, until);
        for(int i=0;i<all.size();i++)
        {
            addBalance(list, all[i].payerId, all[i].amount);
            for(int j=0;j<all[i].shareCount;j++)
            {
                addBalance(list, all[i].shareUsers[j], -all[i].shares[j]);
            }
        }

        for(int i=0;i<db.payments.size();i++)
        {
            Payment& p=db.payments[i];
            if(p.groupId==groupId && p.confirmed && p.time<=until)
            {
                addBalance(list, p.fromUser, p.amount);
                addBalance(list, p.toUser, -p.amount);
            }
        }
        return list;
    }

    long long getBalance(int groupId, int userId)
    {
        DynamicArray<Balance> list=getBalances(groupId);
        for(int i=0;i<list.size();i++)
        {
            if(list[i].userId==userId)
            {
                return list[i].amount;
            }
        }
        return 0;
    }

    DynamicArray<Cycle> getCycles(int groupId)
    {
        return makeDebts(groupId).cancelCycles();
    }

    DynamicArray<Transfer> getTransfers(int groupId)
    {
        DebtGraph debts=makeDebts(groupId);
        debts.cancelCycles();
        return settleUp.settle(debts.getBalances());
    }

    DynamicArray<Transfer> getAllDebts(int userId)
    {
        DebtGraph all;
        DynamicArray<int> ids=groups.getUserGroups(userId);
        for(int i=0;i<ids.size();i++)
        {
            DynamicArray<Transfer> transfers=getTransfers(ids[i]);
            for(int j=0;j<transfers.size();j++)
            {
                all.addDebt(transfers[j].from, transfers[j].to, transfers[j].amount);
            }
        }
        return all.getUserDebts(userId);
    }

    string pay(int fromUser, int toUser, int groupId, int amount)
    {
        if(groupId==-1)
        {
            long long owed=0;
            DynamicArray<Transfer> debts=getAllDebts(fromUser);
            for(int i=0;i<debts.size();i++)
            {
                if(debts[i].from==fromUser && debts[i].to==toUser)
                {
                    owed=debts[i].amount;
                }
            }
            if(amount<1 || amount>owed)
            {
                return "You do not owe this much";
            }
        }
        else
        {
            if(!groups.isMember(groupId, fromUser) || !groups.isMember(groupId, toUser))
            {
                return "You must both be in this group";
            }
            if(amount<1 || amount>-getBalance(groupId, fromUser))
            {
                return "You do not owe this much";
            }
            if(amount>getBalance(groupId, toUser))
            {
                return "This person is not owed this much";
            }
        }
        for(int i=0;i<db.payments.size();i++)
        {
            Payment& old=db.payments[i];
            if(old.fromUser==fromUser && old.toUser==toUser && old.groupId==groupId && !old.confirmed)
            {
                return "Your last payment to this person is not confirmed yet";
            }
        }
        string error=savePayment(fromUser, toUser, groupId, amount, false);
        if(error=="")
        {
            db.log.add("PAYMENT_ADD", fromUser, groupId, to_string(amount));
            updateBoth(fromUser, toUser);
        }
        return error;
    }

    string confirm(int paymentId, int userId)
    {
        if(paymentId<1 || paymentId>db.payments.size() || db.payments[paymentId-1].toUser!=userId)
        {
            return "You cannot confirm this payment";
        }
        Payment p=db.payments[paymentId-1];
        if(p.confirmed)
        {
            return "This payment is already confirmed";
        }
        if(p.groupId==-1)
        {
            string error=payAllGroups(p.fromUser, p.toUser, p.amount);
            if(error!="")
            {
                return error;
            }
        }
        p.confirmed=true;
        if(!db.paymentFile.update(paymentId-1, p))
        {
            return "Could not save the payment";
        }
        db.payments[paymentId-1]=p;
        db.log.add("PAYMENT_CONFIRM", userId, p.groupId, to_string(p.amount));
        updateBoth(p.fromUser, p.toUser);
        return "";
    }

    DynamicArray<Payment> getWaiting(int userId)
    {
        DynamicArray<Payment> list;
        for(int i=0;i<db.payments.size();i++)
        {
            if(db.payments[i].toUser==userId && !db.payments[i].confirmed)
            {
                list.pushBack(db.payments[i]);
            }
        }
        return list;
    }

    int getNudgesLeft(int userId)
    {
        CircularQueue<long long>* times=nudgeTimes.find(userId);
        if(times==nullptr)
        {
            return db.config.nudgeLimit;
        }
        while(!times->isEmpty() && time(0)-*times->peek()>=db.config.nudgeHours*3600)
        {
            times->dequeue();
        }
        int left=db.config.nudgeLimit-times->size();
        if(left<0)
        {
            left=0;
        }
        return left;
    }

    int getHoursToWait(int userId)
    {
        CircularQueue<long long>* times=nudgeTimes.find(userId);
        if(times==nullptr || times->isEmpty())
        {
            return db.config.nudgeHours;
        }
        long long seconds=*times->peek()+db.config.nudgeHours*3600-time(0);
        return (int)((seconds+3599)/3600);
    }

    string nudge(int fromUser, int toUser)
    {
        bool owesMe=false;
        DynamicArray<Transfer> debts=getAllDebts(fromUser);
        for(int i=0;i<debts.size();i++)
        {
            if(debts[i].from==toUser && debts[i].to==fromUser)
            {
                owesMe=true;
            }
        }
        if(!owesMe)
        {
            return "This person does not owe you anything";
        }

        if(!nudgeTimes.contains(fromUser))
        {
            CircularQueue<long long> empty;
            nudgeTimes.insert(fromUser, empty);
        }
        nudgeTimes.find(fromUser)->enqueue(time(0));
        Nudge n;
        n.fromUser=fromUser;
        n.toUser=toUser;
        n.time=time(0);
        nudges.pushBack(n);
        db.log.add("NUDGE", fromUser, 0, "to "+to_string(toUser));
        updateBoth(fromUser, toUser);
        return "";
    }

    DynamicArray<Nudge> getNudges(int userId)
    {
        DynamicArray<Nudge> list;
        for(int i=0;i<nudges.size();i++)
        {
            if(nudges[i].toUser==userId && time(0)-nudges[i].time<db.config.nudgeHours*3600)
            {
                list.pushBack(nudges[i]);
            }
        }
        return list;
    }
};
