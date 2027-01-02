#pragma once
#include <iostream>
#include <string>
#include "ds/DynamicArray.h"
#include "storage/RecordFile.h"
#include "storage/EventLog.h"
#include "storage/Archive.h"
#include "services/UpdateTracker.h"
#include "models/User.h"
#include "models/Group.h"
#include "models/Hangout.h"
#include "models/Expense.h"
#include "models/Payment.h"
#include "models/ChatMessage.h"
#include "models/Config.h"
using namespace std;

class Database
{
public:
    DynamicArray<User> users;
    DynamicArray<Group> groups;
    DynamicArray<Hangout> hangouts;
    DynamicArray<Expense> expenses;
    DynamicArray<Payment> payments;
    DynamicArray<ChatMessage> chats;
    Config config;

    RecordFile<User> userFile;
    RecordFile<Group> groupFile;
    RecordFile<Hangout> hangoutFile;
    RecordFile<Expense> expenseFile;
    RecordFile<Payment> paymentFile;
    RecordFile<ChatMessage> chatFile;
    RecordFile<Config> configFile;
    EventLog log;
    Archive archive;
    UpdateTracker updates;

    Database(string folder) : userFile(folder+"users.bin"), groupFile(folder+"groups.bin"),
        hangoutFile(folder+"hangouts.bin"), expenseFile(folder+"expenses.bin"),
        paymentFile(folder+"payments.bin"), chatFile(folder+"chats.bin"),
        configFile(folder+"config.bin"), log(folder+"events.log"), archive(folder+"archive.huf")
    {
        
    }

    bool load()
    {
        if(!userFile.open() || !userFile.loadAll(users))
        {
            cout<<"Could not load users.bin"<<endl;
            return false;
        }
        if(!groupFile.open() || !groupFile.loadAll(groups))
        {
            cout<<"Could not load groups.bin"<<endl;
            return false;
        }
        if(!hangoutFile.open() || !hangoutFile.loadAll(hangouts))
        {
            cout<<"Could not load hangouts.bin"<<endl;
            return false;
        }
        if(!expenseFile.open() || !expenseFile.loadAll(expenses))
        {
            cout<<"Could not load expenses.bin"<<endl;
            return false;
        }
        if(!paymentFile.open() || !paymentFile.loadAll(payments))
        {
            cout<<"Could not load payments.bin"<<endl;
            return false;
        }
        if(!chatFile.open() || !chatFile.loadAll(chats))
        {
            cout<<"Could not load chats.bin"<<endl;
            return false;
        }
        if(!configFile.open())
        {
            cout<<"Could not load config.bin"<<endl;
            return false;
        }
        if(configFile.size()==0)
        {
            return configFile.add(config);
        }
        return configFile.read(0, config);
    }
};
