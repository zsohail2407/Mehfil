#pragma once
#include "httplib.h"
#include <cstdlib>
#include <mutex>
#include <string>
#include "server/routes/RouteHelpers.h"
#include "services/AuthService.h"
#include "services/RequestQueue.h"
#include "services/ChatService.h"
#include "services/GroupService.h"
using namespace std;

inline void addChatRoutes(httplib::Server& app, Database* db, AuthService* auth, GroupService* groups, ChatService* chat, RequestQueue* queue)
{
    app.Get("/api/groups/:id/chat", [db, auth, groups, chat, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, false, req, res);
        if(u==nullptr)
        {
            return;
        }
        int groupId=atoi(req.path_params.at("id").c_str());
        if(!groups->isMember(groupId, u->id))
        {
            sendError(res, 403, "You are not in this group");
            return;
        }
        int after=atoi(req.get_param_value("after").c_str());
        DynamicArray<ChatMessage> all=chat->getMessages(groupId, after);
        string list;
        for(int i=0;i<all.size();i++)
        {
            if(i>0)
            {
                list+=",";
            }
            list+="{\"id\":"+to_string(all[i].id)+",\"userId\":"+to_string(all[i].userId);
            list+=",\"username\":"+jsonText(db->users[all[i].userId-1].username);
            list+=",\"hangoutId\":"+to_string(all[i].hangoutId)+",\"time\":"+to_string(all[i].time);
            list+=",\"text\":"+jsonText(all[i].text)+"}";
        }
        sendOk(res, "\"messages\":["+list+"]");
    });

    app.Post("/api/groups/:id/chat", [db, auth, groups, chat, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, true, req, res);
        if(u==nullptr)
        {
            return;
        }
        int groupId=atoi(req.path_params.at("id").c_str());
        if(!groups->isMember(groupId, u->id))
        {
            sendError(res, 403, "You are not in this group");
            return;
        }
        int hangoutId=atoi(req.get_param_value("hangoutId").c_str());
        string error=chat->send(u->id, groupId, hangoutId, req.get_param_value("text"));
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "\"id\":"+to_string(db->chats[db->chats.size()-1].id));
    });

    app.Get("/api/groups/:id/chat/archive", [db, auth, groups, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, false, req, res);
        if(u==nullptr)
        {
            return;
        }
        int groupId=atoi(req.path_params.at("id").c_str());
        if(!groups->isMember(groupId, u->id))
        {
            sendError(res, 403, "You are not in this group");
            return;
        }
        string text;
        int originalBytes, compressedBytes;
        if(!db->archive.read(Archive::CHAT, groupId, text, originalBytes, compressedBytes))
        {
            sendError(res, 500, "Could not read the archive");
            return;
        }
        string sizes=",\"compressedBytes\":"+to_string(compressedBytes)+",\"originalBytes\":"+to_string(originalBytes);
        sendOk(res, "\"text\":"+jsonText(text)+sizes);
    });
}
