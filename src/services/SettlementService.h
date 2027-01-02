#pragma once
#include <ctime>
#include <string>
#include "algo/SettleUp.h"
#include "ds/DynamicArray.h"
#include "services/ExpenseService.h"
#include "services/GroupService.h"
#include "storage/Database.h"
using namespace std;

class SettlementService
{
private:
    Database& db;
    GroupService& groups;
    ExpenseService& expenses;
    SettleUp settleUp;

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

public:
    SettlementService(Database& database, GroupService& groupService, ExpenseService& expenseService) : db(database), groups(groupService), expenses(expenseService)
    {
    }

    DynamicArray<Balance> getBalances(int groupId)
    {
        DynamicArray<Balance> list;
        Group* g=groups.getGroup(groupId);
        for(int i=0;i<g->memberCount;i++)
        {
            addBalance(list, g->members[i], 0);
        }

        DynamicArray<Expense> all=expenses.getGroupExpenses(groupId);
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
            if(p.groupId==groupId && p.confirmed)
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

    DynamicArray<Transfer> getTransfers(int groupId)
    {
        return settleUp.settle(getBalances(groupId));
    }

    string pay(int fromUser, int toUser, int groupId, int amount)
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
        for(int i=0;i<db.payments.size();i++)
        {
            Payment& old=db.payments[i];
            if(old.fromUser==fromUser && old.toUser==toUser && old.groupId==groupId && !old.confirmed)
            {
                return "Your last payment to this person is not confirmed yet";
            }
        }

        Payment p={};
        p.id=db.payments.size()+1;
        p.fromUser=fromUser;
        p.toUser=toUser;
        p.groupId=groupId;
        p.amount=amount;
        p.time=time(0);
        if(!db.paymentFile.add(p))
        {
            return "Could not save the payment";
        }
        db.payments.pushBack(p);
        db.log.add("PAYMENT_ADD", fromUser, groupId, to_string(amount));
        return "";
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
        p.confirmed=true;
        if(!db.paymentFile.update(paymentId-1, p))
        {
            return "Could not save the payment";
        }
        db.payments[paymentId-1]=p;
        db.log.add("PAYMENT_CONFIRM", userId, p.groupId, to_string(p.amount));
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
};
