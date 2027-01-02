#pragma once
#include <ctime>
#include <string>
#include "ds/DynamicArray.h"
#include "services/GroupService.h"
#include "storage/Database.h"
using namespace std;

class ChatService
{
private:
    Database& db;
    GroupService& groups;

public:
    ChatService(Database& database, GroupService& groupService) : db(database), groups(groupService)
    {
    }

    string send(int userId, int groupId, int hangoutId, string text)
    {
        if(!groups.isMember(groupId, userId))
        {
            return "You are not in this group";
        }
        if(hangoutId!=0)
        {
            if(hangoutId<1 || hangoutId>db.hangouts.size() || db.hangouts[hangoutId-1].groupId!=groupId)
            {
                return "This hangout is not in this group";
            }
        }
        bool empty=true;
        for(int i=0;i<(int)text.length();i++)
        {
            if(text[i]=='\n' || text[i]=='\r')
            {
                text[i]=' ';
            }
            if(text[i]!=' ')
            {
                empty=false;
            }
        }
        if(empty || text.length()>299)
        {
            return "Message must be 1 to 299 letters";
        }

        ChatMessage c={};
        c.id=1;
        if(!db.chats.isEmpty())
        {
            c.id=db.chats[db.chats.size()-1].id+1;
        }
        c.groupId=groupId;
        c.hangoutId=hangoutId;
        c.userId=userId;
        c.time=time(0);
        text.copy(c.text, 299);
        if(!db.chatFile.add(c))
        {
            return "Could not save the message";
        }
        db.chats.pushBack(c);
        db.updates.changed(groupId);
        return "";
    }

    DynamicArray<ChatMessage> getMessages(int groupId, int after)
    {
        DynamicArray<ChatMessage> list;
        for(int i=0;i<db.chats.size();i++)
        {
            if(db.chats[i].groupId==groupId && db.chats[i].id>after)
            {
                list.pushBack(db.chats[i]);
            }
        }
        return list;
    }

    int archiveOld()
    {
        DynamicArray<string> texts;
        for(int i=0;i<db.groups.size();i++)
        {
            texts.pushBack("");
        }

        long long oldest=time(0)-(long long)db.config.archiveDays*86400;
        int count=0;
        while(count<db.chats.size()-1 && db.chats[count].time<oldest)
        {
            ChatMessage& c=db.chats[count];
            string line=to_string(c.time)+"|"+db.users[c.userId-1].username+"|"+c.text+"\n";
            texts[c.groupId-1]+=line;
            count++;
        }
        if(count==0)
        {
            return 0;
        }

        for(int i=0;i<texts.size();i++)
        {
            if(texts[i]!="")
            {
                if(!db.archive.add(Archive::CHAT, i+1, texts[i]))
                {
                    return -1;
                }
                db.updates.changed(i+1);
            }
        }

        DynamicArray<ChatMessage> left;
        for(int i=count;i<db.chats.size();i++)
        {
            left.pushBack(db.chats[i]);
        }
        if(!db.chatFile.replaceAll(left))
        {
            return -1;
        }
        db.chats=left;
        db.log.add("ARCHIVE", 0, 0, to_string(count)+" messages");
        return count;
    }
};
