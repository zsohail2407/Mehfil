#pragma once
#include <cstdlib>
#include <ctime>
#include <string>
#include "ds/CircularLinkedList.h"
#include "ds/DynamicArray.h"
#include "ds/HashTable.h"
#include "ds/SkipList.h"
#include "services/ExpenseService.h"
#include "services/GroupService.h"
#include "storage/Database.h"
#include "utils/StringUtils.h"
#include "utils/TimeUtils.h"
using namespace std;

struct Wrapped
{
    long long totalSpent;
    int hangoutCount;
    int favouritePlace;
    int mostFrequentFriend;
    int biggestSpender;
};

class HangoutService
{
private:
    Database& db;
    GroupService& groups;
    ExpenseService& expenses;
    HashTable<int, SkipList<int>> byDate;
    HashTable<int, DynamicArray<int>> home;

    void addToMemory(const Hangout& h)
    {
        if(!byDate.contains(h.groupId))
        {
            SkipList<int> empty;
            byDate.insert(h.groupId, empty);
        }
        byDate.find(h.groupId)->insert(h.date, h.id);
        DynamicArray<int> nobody;
        home.insert(h.id, nobody);
    }

    CircularLinkedList<int> getTurns(int groupId)
    {
        CircularLinkedList<int> turns;
        Group* g=groups.getGroup(groupId);
        for(int i=0;i<g->memberCount;i++)
        {
            turns.insert(g->members[i]);
        }
        for(int i=db.hangouts.size()-1;i>=0;i--)
        {
            Hangout& h=db.hangouts[i];
            if(h.groupId==groupId && h.treatUser!=0 && turns.setCurrent(h.treatUser))
            {
                turns.moveNext();
                return turns;
            }
        }
        return turns;
    }

    int mostCommon(DynamicArray<int>& ids)
    {
        HashTable<int, int> counts;
        int best=0;
        int bestCount=0;
        for(int i=0;i<ids.size();i++)
        {
            int times=1;
            if(counts.contains(ids[i]))
            {
                times=*counts.find(ids[i])+1;
            }
            counts.insert(ids[i], times);
            if(times>bestCount)
            {
                best=ids[i];
                bestCount=times;
            }
        }
        return best;
    }

public:
    HangoutService(Database& database, GroupService& groupService, ExpenseService& expenseService) : db(database), groups(groupService), expenses(expenseService)
    {
        for(int i=0;i<db.hangouts.size();i++)
        {
            addToMemory(db.hangouts[i]);
        }
        DynamicArray<string> lines=db.log.getLines("CHECKIN");
        for(int i=0;i<lines.size();i++)
        {
            DynamicArray<string> parts=split(lines[i], '|');
            DynamicArray<int>* list=home.find(atoi(parts[4].c_str()));
            if(list!=nullptr)
            {
                list->pushBack(atoi(parts[2].c_str()));
            }
        }
    }

    Hangout* getHangout(int id)
    {
        if(id<1 || id>db.hangouts.size())
        {
            return nullptr;
        }
        return &db.hangouts[id-1];
    }

    int getTreatTurn(int groupId)
    {
        CircularLinkedList<int> turns=getTurns(groupId);
        return *turns.getCurrent();
    }

    string create(int userId, int groupId, int placeId, long long date, string attendees, bool isTreat)
    {
        if(date<0)
        {
            return "The date must look like 2027-01-31";
        }
        if(placeId<0)
        {
            return "This place does not exist";
        }
        DynamicArray<int> users=splitIds(attendees, ',');
        for(int i=0;i<users.size();i++)
        {
            if(!groups.isMember(groupId, users[i]))
            {
                return "Everyone at the hangout must be in the group";
            }
        }

        Hangout h={};
        h.id=db.hangouts.size()+1;
        h.groupId=groupId;
        h.placeId=placeId;
        h.date=date;
        h.attendeeCount=users.size();
        for(int i=0;i<users.size();i++)
        {
            h.attendees[i]=users[i];
        }
        if(isTreat)
        {
            CircularLinkedList<int> turns=getTurns(groupId);
            while(users.indexOf(*turns.getCurrent())==-1)
            {
                turns.moveNext();
            }
            h.treatUser=*turns.getCurrent();
        }
        if(!db.hangoutFile.add(h))
        {
            return "Could not save the hangout";
        }
        db.hangouts.pushBack(h);
        addToMemory(h);
        db.log.add("HANGOUT_ADD", userId, groupId, to_string(h.id));
        db.updates.changed(groupId);
        return "";
    }

    string checkIn(int hangoutId, int userId)
    {
        Hangout* h=getHangout(hangoutId);
        bool came=false;
        for(int i=0;h!=nullptr && i<h->attendeeCount;i++)
        {
            if(h->attendees[i]==userId)
            {
                came=true;
            }
        }
        if(!came)
        {
            return "You are not in this hangout";
        }
        if(h->date>time(0))
        {
            return "This hangout has not happened yet";
        }
        if(isHome(hangoutId, userId))
        {
            return "";
        }
        if(!db.log.add("CHECKIN", userId, h->groupId, to_string(hangoutId)))
        {
            return "Could not save this";
        }
        home.find(hangoutId)->pushBack(userId);
        db.updates.changed(h->groupId);
        return "";
    }

    bool isHome(int hangoutId, int userId)
    {
        return home.find(hangoutId)->indexOf(userId)!=-1;
    }

    DynamicArray<Hangout> getTimeline(int groupId, long long from, long long to)
    {
        DynamicArray<Hangout> list;
        SkipList<int>* dates=byDate.find(groupId);
        if(dates==nullptr)
        {
            return list;
        }
        DynamicArray<int> ids=dates->getRange(from, to);
        for(int i=0;i<ids.size();i++)
        {
            list.pushBack(db.hangouts[ids[i]-1]);
        }
        return list;
    }

    long long getTotalSpent(const Hangout& h)
    {
        long long total=0;
        DynamicArray<Expense> all=expenses.getGroupExpenses(h.groupId);
        for(int i=0;i<all.size();i++)
        {
            if(all[i].hangoutId==h.id)
            {
                total+=all[i].amount;
            }
        }
        return total;
    }

    Wrapped getWrapped(int groupId, int userId, long long from, long long to)
    {
        Wrapped w={};
        DynamicArray<Hangout> all=getTimeline(groupId, from, to);
        w.hangoutCount=all.size();
        DynamicArray<int> places;
        DynamicArray<int> friends;
        for(int i=0;i<all.size();i++)
        {
            if(all[i].placeId!=0)
            {
                places.pushBack(all[i].placeId);
            }
            DynamicArray<int> others;
            bool came=false;
            for(int j=0;j<all[i].attendeeCount;j++)
            {
                if(all[i].attendees[j]==userId)
                {
                    came=true;
                }
                else
                {
                    others.pushBack(all[i].attendees[j]);
                }
            }
            for(int j=0;came && j<others.size();j++)
            {
                friends.pushBack(others[j]);
            }
        }
        w.favouritePlace=mostCommon(places);
        w.mostFrequentFriend=mostCommon(friends);

        HashTable<int, long long> paid;
        long long most=0;
        DynamicArray<Expense> bills=expenses.getExpensesBetween(groupId, from, to);
        for(int i=0;i<bills.size();i++)
        {
            int payer=bills[i].payerId;
            long long amount=bills[i].amount;
            w.totalSpent+=amount;
            if(paid.contains(payer))
            {
                amount+=*paid.find(payer);
            }
            paid.insert(payer, amount);
            if(amount>most)
            {
                most=amount;
                w.biggestSpender=payer;
            }
        }
        return w;
    }
};
