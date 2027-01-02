#pragma once
#include <ctime>
#include <string>
#include "algo/BillSplitter.h"
#include "ds/BloomFilter.h"
#include "ds/CategoryTree.h"
#include "ds/DynamicArray.h"
#include "ds/HashTable.h"
#include "ds/LinkedList.h"
#include "ds/SkipList.h"
#include "ds/Stack.h"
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
    static const int OTHER=12;
    HashTable<int, LinkedList<int>> history;
    HashTable<int, Stack<int>> undoStacks;
    BloomFilter seen;
    CategoryTree categories;
    HashTable<string, int> seenIds;
    HashTable<int, SkipList<int>> byDate;

    void makeCategories()
    {
        categories.add(1, 0, "Food");
        categories.add(2, 1, "Cafe");
        categories.add(3, 1, "Restaurant");
        categories.add(4, 1, "Fast food");
        categories.add(5, 1, "Dessert");
        categories.add(6, 0, "Travel");
        categories.add(7, 6, "Rides");
        categories.add(8, 6, "Petrol");
        categories.add(9, 0, "Fun");
        categories.add(10, 9, "Movies");
        categories.add(11, 9, "Games");
        categories.add(OTHER, 0, "Other");
    }

    int getFirstId(int id)
    {
        while(db.expenses[id-1].previousId!=0)
        {
            id=db.expenses[id-1].previousId;
        }
        return id;
    }

    int getLatestId(int id)
    {
        return *history.find(getFirstId(id))->get(0);
    }

    bool isActive(int id)
    {
        return getLatestId(id)==id && !db.expenses[id-1].deleted;
    }

    string makeKey(const Expense& e)
    {
        string key=to_string(e.groupId)+"|"+to_string(e.amount)+"|"+e.description;
        for(int i=0;i<(int)key.length();i++)
        {
            if(key[i]>='A' && key[i]<='Z')
            {
                key[i]=key[i]-'A'+'a';
            }
        }
        return key;
    }

    void addToMemory(const Expense& e)
    {
        if(e.version==1)
        {
            LinkedList<int> empty;
            history.insert(e.id, empty);
            if(!byDate.contains(e.groupId))
            {
                SkipList<int> emptyList;
                byDate.insert(e.groupId, emptyList);
            }
            byDate.find(e.groupId)->insert(e.time, e.id);
            if(!undoStacks.contains(e.payerId))
            {
                Stack<int> emptyStack;
                undoStacks.insert(e.payerId, emptyStack);
            }
            undoStacks.find(e.payerId)->push(e.id);
        }
        history.find(getFirstId(e.id))->insertFront(e.id);

        if(e.deleted)
        {
            undoStacks.find(e.payerId)->pop();
        }
        else if(!isDuplicate(e))
        {
            seen.add(makeKey(e));
            seenIds.insert(makeKey(e), e.id);
        }
    }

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
        if(e.hangoutId!=0 && db.hangouts[e.hangoutId-1].groupId!=e.groupId)
        {
            return "This hangout is not in this group";
        }
        if(!categories.contains(e.categoryId))
        {
            return "This category does not exist";
        }
        e.id=db.expenses.size()+1;
        e.time=time(0);
        if(!db.expenseFile.add(e))
        {
            return "Could not save the expense";
        }
        db.expenses.pushBack(e);
        addToMemory(e);
        db.updates.changed(e.groupId);
        return "";
    }

public:
    ExpenseService(Database& database, GroupService& groupService) : db(database), groups(groupService)
    {
        makeCategories();
        for(int i=0;i<db.expenses.size();i++)
        {
            addToMemory(db.expenses[i]);
        }
    }

    bool isDuplicate(const Expense& e)
    {
        string key=makeKey(e);
        if(!seen.mightContain(key))
        {
            return false;
        }
        int* id=seenIds.find(key);
        return id!=nullptr && isActive(*id);
    }

    Expense* getExpense(int id)
    {
        if(id<1 || id>db.expenses.size())
        {
            return nullptr;
        }
        return &db.expenses[id-1];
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

    string edit(int oldId, Expense& e, int userId)
    {
        if(!isActive(oldId))
        {
            return "This expense was already changed or removed";
        }
        e.previousId=oldId;
        e.version=db.expenses[oldId-1].version+1;
        e.deleted=false;
        string error=save(e);
        if(error=="")
        {
            db.log.add("EXPENSE_EDIT", userId, e.groupId, e.description);
        }
        return error;
    }

    string undo(int userId)
    {
        Stack<int>* stack=undoStacks.find(userId);
        if(stack==nullptr || stack->isEmpty())
        {
            return "There is nothing to undo";
        }
        int firstId=*stack->top();
        if(time(0)-db.expenses[firstId-1].time>db.config.undoMinutes*60)
        {
            return "It is too late to undo your last expense";
        }

        Expense e=db.expenses[getLatestId(firstId)-1];
        e.previousId=e.id;
        e.version++;
        e.deleted=true;
        string error=save(e);
        if(error=="")
        {
            db.log.add("EXPENSE_UNDO", userId, e.groupId, e.description);
        }
        return error;
    }

    DynamicArray<Expense> getHistory(int id)
    {
        LinkedList<int>* versions=history.find(getFirstId(id));
        DynamicArray<Expense> list;
        for(int i=0;i<versions->size();i++)
        {
            list.pushBack(db.expenses[*versions->get(i)-1]);
        }
        return list;
    }

    DynamicArray<Expense> getGroupExpenses(int groupId)
    {
        DynamicArray<Expense> list;
        for(int i=0;i<db.expenses.size();i++)
        {
            if(db.expenses[i].groupId==groupId && isActive(i+1))
            {
                list.pushBack(db.expenses[i]);
            }
        }
        return list;
    }

    DynamicArray<Expense> getExpensesBetween(int groupId, long long from, long long to)
    {
        DynamicArray<Expense> list;
        SkipList<int>* dates=byDate.find(groupId);
        if(dates==nullptr)
        {
            return list;
        }
        DynamicArray<int> ids=dates->getRange(from, to);
        for(int i=0;i<ids.size();i++)
        {
            Expense& e=db.expenses[getLatestId(ids[i])-1];
            if(!e.deleted)
            {
                list.pushBack(e);
            }
        }
        return list;
    }

    DynamicArray<Category> getSpending(int groupId)
    {
        CategoryTree tree=categories;
        DynamicArray<Expense> all=getGroupExpenses(groupId);
        for(int i=0;i<all.size();i++)
        {
            int id=all[i].categoryId;
            if(id==0)
            {
                id=OTHER;
            }
            tree.addAmount(id, all[i].amount);
        }
        tree.addUp();
        return tree.getList();
    }
};
