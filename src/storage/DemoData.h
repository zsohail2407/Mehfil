#pragma once
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include "services/AuthService.h"
#include "services/ChatService.h"
#include "services/ExpenseService.h"
#include "services/GroupService.h"
#include "services/HangoutService.h"
#include "services/SettlementService.h"
#include "storage/Database.h"
#include "utils/StringUtils.h"
#include "utils/TimeUtils.h"
using namespace std;

class DemoData
{
private:
    Database& db;
    AuthService auth;
    GroupService groups;
    ExpenseService expenses;
    SettlementService settlement;
    HangoutService hangouts;
    ChatService chat;

    int findUser(string name)
    {
        for(int i=0;i<db.users.size();i++)
        {
            if(db.users[i].username==name)
            {
                return db.users[i].id;
            }
        }
        return 0;
    }

    void addToGroup(int userId, string name)
    {
        for(int i=0;i<db.groups.size();i++)
        {
            if(db.groups[i].name==name)
            {
                groups.join(db.groups[i].inviteCode, userId);
                return;
            }
        }
        groups.create(name, userId);
    }

    bool addUsers(string path)
    {
        ifstream file(path);
        string line;
        getline(file, line);
        while(getline(file, line))
        {
            DynamicArray<string> parts=split(line, ',');
            if(parts.size()==4)
            {
                auth.signup(parts[0], parts[1], atoi(parts[2].c_str()));
                addToGroup(findUser(parts[0]), parts[3]);
            }
        }
        return db.users.size()>=5 && db.groups.size()>=3;
    }

    void addChats(string path)
    {
        ifstream file(path);
        string line;
        int minutes=0;
        while(getline(file, line))
        {
            DynamicArray<string> parts=split(line, '|');
            if(parts.size()==3 && chat.send(findUser(parts[1]), 1, 0, parts[2])=="")
            {
                int last=db.chats.size()-1;
                db.chats[last].time=readDate(parts[0])+DAY/2+minutes*60;
                db.chatFile.update(last, db.chats[last]);
                minutes++;
            }
        }
    }

    void addBill(int groupId, int payer, int hangoutId, int category, string date, string name, int total, string present)
    {
        Expense e={};
        e.groupId=groupId;
        e.payerId=payer;
        e.hangoutId=hangoutId;
        e.categoryId=category;
        name.copy(e.description, 59);
        expenses.splitEqual(e, total, present);
        if(expenses.add(e)=="")
        {
            int last=db.expenses.size()-1;
            db.expenses[last].time=readDate(date)+DAY/2;
            db.expenseFile.update(last, db.expenses[last]);
        }
    }

    void addPayments()
    {
        Transfer first=settlement.getTransfers(1)[0];
        settlement.pay(first.from, first.to, 1, (int)first.amount);
        settlement.confirm(1, first.to);
        db.payments[0].time=readDate("2026-12-28");
        db.paymentFile.update(0, db.payments[0]);

        Transfer second=settlement.getTransfers(1)[0];
        settlement.pay(second.from, second.to, 1, (int)second.amount);
    }

public:
    DemoData(Database& database) : db(database), auth(database), groups(database), expenses(database, groups),
        settlement(database, groups, expenses), hangouts(database, groups, expenses), chat(database, groups)
    {
    }

    bool load(string folder)
    {
        if(!addUsers(folder+"demo_users.csv"))
        {
            cout<<"Could not load the demo users"<<endl;
            return false;
        }
        addChats(folder+"demo_chats.txt");

        hangouts.create(1, 1, 0, readDate("2026-10-17"), "1,2,3,4,5", true);
        hangouts.create(2, 1, 0, readDate("2026-11-07"), "1,2,3,4", true);
        hangouts.create(5, 1, 0, readDate("2026-12-05"), "1,2,3,4,5", true);
        hangouts.create(1, 1, 0, readDate("2026-12-26"), "1,3,5", false);
        hangouts.checkIn(4, 1);
        hangouts.checkIn(4, 3);

        addBill(1, 1, 1, 3, "2026-10-17", "Karahi dinner", 600000, "1,2,3,4,5");
        addBill(1, 2, 1, 5, "2026-10-17", "Kulfi", 75000, "1,2,3,4,5");
        addBill(1, 3, 2, 2, "2026-11-07", "Chai and paratha", 180000, "1,2,3,4");
        addBill(1, 4, 2, 7, "2026-11-07", "Careem", 90000, "1,2,3,4");
        addBill(1, 5, 3, 10, "2026-12-05", "Cinema tickets", 500000, "1,2,3,4,5");
        addBill(1, 2, 3, 4, "2026-12-05", "Popcorn", 125000, "1,2,3,4,5");
        addBill(1, 1, 4, 4, "2026-12-26", "Burgers", 240000, "1,3,5");

        addBill(2, 2, 0, 12, "2026-11-20", "Project printing", 90000, "1,2,4");
        addBill(2, 4, 0, 2, "2026-12-10", "Lunch", 150000, "1,2,4");

        addBill(3, 2, 0, 12, "2026-12-18", "Jacket for Ali", 500000, "1");
        addBill(3, 3, 0, 12, "2026-12-18", "Boots for Sara", 300000, "2");
        addBill(3, 1, 0, 6, "2026-12-19", "Bus ticket for Hira", 300000, "3");

        addPayments();
        cout<<"Demo data is loaded"<<endl;
        return true;
    }
};
