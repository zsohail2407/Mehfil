#pragma once
#include <string>
#include "ds/DynamicArray.h"
#include "ds/HashTable.h"
#include "storage/Database.h"
#include "utils/StringUtils.h"
using namespace std;

class GroupService
{
private:
    Database& db;
    HashTable<string, int> codes;
    HashTable<int, DynamicArray<int>> userGroups;

    void addToUser(int userId, int groupId)
    {
        if(!userGroups.contains(userId))
        {
            DynamicArray<int> empty;
            userGroups.insert(userId, empty);
        }
        userGroups.find(userId)->pushBack(groupId);
    }

public:
    GroupService(Database& database) : db(database)
    {
        for(int i=0;i<db.groups.size();i++)
        {
            Group& g=db.groups[i];
            codes.insert(g.inviteCode, g.id);
            for(int j=0;j<g.memberCount;j++)
            {
                addToUser(g.members[j], g.id);
            }
        }
    }

    Group* getGroup(int id)
    {
        if(id<1 || id>db.groups.size())
        {
            return nullptr;
        }
        return &db.groups[id-1];
    }

    Group* getByCode(const string& code)
    {
        int* id=codes.find(code);
        if(id==nullptr)
        {
            return nullptr;
        }
        return getGroup(*id);
    }

    DynamicArray<int> getUserGroups(int userId)
    {
        DynamicArray<int>* list=userGroups.find(userId);
        if(list==nullptr)
        {
            DynamicArray<int> empty;
            return empty;
        }
        return *list;
    }

    bool isMember(int groupId, int userId)
    {
        Group* g=getGroup(groupId);
        if(g==nullptr)
        {
            return false;
        }
        for(int i=0;i<g->memberCount;i++)
        {
            if(g->members[i]==userId)
            {
                return true;
            }
        }
        return false;
    }

    string create(const string& name, int userId)
    {
        if(name.length()<1 || name.length()>39)
        {
            return "Group name must be 1 to 39 characters";
        }
        if(getUserGroups(userId).size()>=db.config.maxGroups)
        {
            return "You are already in too many groups";
        }

        string code=randomCode(6);
        while(codes.contains(code))
        {
            code=randomCode(6);
        }
        Group g={};
        g.id=db.groups.size()+1;
        name.copy(g.name, 39);
        code.copy(g.inviteCode, 9);
        g.memberCount=1;
        g.members[0]=userId;

        if(!db.groupFile.add(g))
        {
            return "Could not save the group";
        }
        db.groups.pushBack(g);
        codes.insert(code, g.id);
        addToUser(userId, g.id);
        db.log.add("GROUP_JOIN", userId, g.id, "created");
        return "";
    }

    string join(const string& code, int userId)
    {
        Group* found=getByCode(code);
        if(found==nullptr)
        {
            return "This invite code is wrong";
        }
        if(isMember(found->id, userId))
        {
            return "You are already in this group";
        }
        if(found->memberCount>=db.config.maxMembers || found->memberCount>=MAX_MEMBERS)
        {
            return "This group is full";
        }
        if(getUserGroups(userId).size()>=db.config.maxGroups)
        {
            return "You are already in too many groups";
        }

        Group g=*found;
        g.members[g.memberCount]=userId;
        g.memberCount++;
        if(!db.groupFile.update(g.id-1, g))
        {
            return "Could not save the group";
        }
        *found=g;
        addToUser(userId, g.id);
        db.log.add("GROUP_JOIN", userId, g.id, "joined");
        db.updates.changed(g.id);
        return "";
    }

    string leave(int groupId, int userId)
    {
        if(!isMember(groupId, userId))
        {
            return "You are not in this group";
        }

        Group g=*getGroup(groupId);
        int index=0;
        while(g.members[index]!=userId)
        {
            index++;
        }
        for(int i=index;i<g.memberCount-1;i++)
        {
            g.members[i]=g.members[i+1];
        }
        g.memberCount--;
        if(!db.groupFile.update(g.id-1, g))
        {
            return "Could not save the group";
        }
        *getGroup(groupId)=g;
        DynamicArray<int>* list=userGroups.find(userId);
        list->removeAt(list->indexOf(groupId));
        db.updates.changed(groupId);
        return "";
    }
};
