#pragma once
#include <ctime>
#include <string>
#include "algo/BillSplitter.h"
#include "ds/DynamicArray.h"
#include "services/GroupService.h"
#include "storage/Database.h"
#include "utils/StringUtils.h"
using namespace std;

class ExpenseService
{
private:
    Database& db;
    GroupService& groups;
    BillSplitter splitter;

    string checkMembers(int groupId, DynamicArray<int>& users)
    {
        for(int i=0;i<users.size();i++)
        {
            if(!groups.isMember(groupId, users[i]))
            {
                return "Everyone sharing the bill must be in the group";
            }
        }
        return "";
    }

    string save(Expense& e)
    {
        if(e.description[0]==0)
        {
            return "Please write a description";
        }
        if(e.hangoutId<0 || e.hangoutId>db.hangouts.size())
        {
            return "This hangout does not exist";
        }
        e.id=db.expenses.size()+1;
        e.time=time(0);
        if(!db.expenseFile.add(e))
        {
            return "Could not save the expense";
        }
        db.expenses.pushBack(e);
        return "";
    }

public:
    ExpenseService(Database& database, GroupService& groupService) : db(database), groups(groupService)
    {
    }

    string splitEqual(Expense& e, int total, const string& present)
    {
        if(total<1 || total>MAX_AMOUNT)
        {
            return "The total is not valid";
        }
        DynamicArray<int> users=splitIds(present, ',');
        string error=checkMembers(e.groupId, users);
        if(error=="")
        {
            splitter.splitEqual(e, total, users);
        }
        return error;
    }

    string splitItems(Expense& e, const string& text, int taxAndTip)
    {
        if(taxAndTip<0 || taxAndTip>MAX_AMOUNT)
        {
            return "The tax and tip is not valid";
        }
        DynamicArray<string> lines=split(text, '|');
        DynamicArray<BillItem> items;
        long long total=taxAndTip;
        for(int i=0;i<lines.size();i++)
        {
            DynamicArray<string> parts=split(lines[i], ':');
            if(parts.size()!=3)
            {
                return "Each item needs a name, a price and people";
            }
            BillItem item;
            item.price=atoi(parts[1].c_str());
            item.users=splitIds(parts[2], ';');
            if(item.price<1 || item.price>MAX_AMOUNT)
            {
                return "An item price is not valid";
            }
            string error=checkMembers(e.groupId, item.users);
            if(error!="")
            {
                return error;
            }
            total+=item.price;
            items.pushBack(item);
        }
        if(total>MAX_AMOUNT)
        {
            return "The total is not valid";
        }
        splitter.splitItems(e, items, taxAndTip);
        return "";
    }

    string add(Expense& e)
    {
        e.previousId=0;
        e.version=1;
        e.deleted=false;
        string error=save(e);
        if(error=="")
        {
            db.log.add("EXPENSE_ADD", e.payerId, e.groupId, e.description);
        }
        return error;
    }

    DynamicArray<Expense> getGroupExpenses(int groupId)
    {
        DynamicArray<Expense> list;
        for(int i=0;i<db.expenses.size();i++)
        {
            if(db.expenses[i].groupId==groupId)
            {
                list.pushBack(db.expenses[i]);
            }
        }
        return list;
    }
};
