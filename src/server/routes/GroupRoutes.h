#pragma once
#include "httplib.h"
#include <cstdlib>
#include <mutex>
#include <string>
#include "server/routes/RouteHelpers.h"
#include "services/AuthService.h"
#include "services/RequestQueue.h"
#include "services/GroupService.h"
#include "services/SettlementService.h"
using namespace std;

inline void addGroupRoutes(httplib::Server& app, Database* db, AuthService* auth, GroupService* groups, SettlementService* settlement, RequestQueue* queue)
{
    app.Get("/api/groups", [db, auth, groups, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, false, req, res);
        if(u==nullptr)
        {
            return;
        }
        DynamicArray<int> ids=groups->getUserGroups(u->id);
        string list;
        for(int i=0;i<ids.size();i++)
        {
            Group* g=groups->getGroup(ids[i]);
            if(i>0)
            {
                list+=",";
            }
            list+="{\"id\":"+to_string(g->id)+",\"name\":"+jsonText(g->name);
            list+=",\"memberCount\":"+to_string(g->memberCount)+"}";
        }
        sendOk(res, "\"groups\":["+list+"]");
    });

    app.Post("/api/groups", [db, auth, groups, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, true, req, res);
        if(u==nullptr)
        {
            return;
        }
        string error=groups->create(req.get_param_value("name"), u->id);
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        Group* g=groups->getGroup(db->groups.size());
        sendOk(res, "\"id\":"+to_string(g->id)+",\"inviteCode\":"+jsonText(g->inviteCode));
    });

    app.Post("/api/groups/join", [db, auth, groups, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, true, req, res);
        if(u==nullptr)
        {
            return;
        }
        string code=req.get_param_value("code");
        string error=groups->join(code, u->id);
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "\"id\":"+to_string(groups->getByCode(code)->id));
    });

    app.Post("/api/groups/:id/leave", [db, auth, groups, settlement, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, true, req, res);
        if(u==nullptr)
        {
            return;
        }
        int id=atoi(req.path_params.at("id").c_str());
        if(groups->isMember(id, u->id) && settlement->getBalance(id, u->id)!=0)
        {
            sendError(res, 400, "Settle up before you leave this group");
            return;
        }
        string error=groups->leave(id, u->id);
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "");
    });

    app.Get("/api/groups/:id", [db, auth, groups, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, false, req, res);
        if(u==nullptr)
        {
            return;
        }
        int id=atoi(req.path_params.at("id").c_str());
        if(!groups->isMember(id, u->id))
        {
            sendError(res, 403, "You are not in this group");
            return;
        }
        Group* g=groups->getGroup(id);
        string members;
        for(int i=0;i<g->memberCount;i++)
        {
            if(i>0)
            {
                members+=",";
            }
            members+=userJson(db->users[g->members[i]-1]);
        }
        string reply="\"id\":"+to_string(g->id)+",\"name\":"+jsonText(g->name);
        reply+=",\"inviteCode\":"+jsonText(g->inviteCode)+",\"members\":["+members+"]";
        sendOk(res, reply);
    });

    app.Get("/api/groups/:id/updates", [db, auth, groups, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, false, req, res);
        if(u==nullptr)
        {
            return;
        }
        int id=atoi(req.path_params.at("id").c_str());
        if(!groups->isMember(id, u->id))
        {
            sendError(res, 403, "You are not in this group");
            return;
        }
        sendOk(res, "\"version\":"+to_string(db->updates.getVersion(id)));
    });
}
