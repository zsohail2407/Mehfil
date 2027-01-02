#pragma once
#include "httplib.h"
#include <cstdlib>
#include <mutex>
#include <string>
#include "server/routes/RouteHelpers.h"
#include "services/AuthService.h"
#include "services/RequestQueue.h"
#include "services/GroupService.h"
using namespace std;

inline void addAuthRoutes(httplib::Server& app, Database* db, AuthService* auth, GroupService* groups, RequestQueue* queue)
{
    app.Post("/api/auth/signup", [db, auth, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        if(isLocked(db->config, true, res))
        {
            return;
        }
        string username=req.get_param_value("username");
        string password=req.get_param_value("password");
        int homeArea=-1;
        if(req.get_param_value("homeArea")!="")
        {
            homeArea=atoi(req.get_param_value("homeArea").c_str());
        }
        string error=auth->signup(username, password, homeArea);
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "\"id\":"+to_string(db->users.size()));
    });

    app.Post("/api/auth/login", [db, auth, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        if(isLocked(db->config, false, res))
        {
            return;
        }
        string token=auth->login(req.get_param_value("username"), req.get_param_value("password"));
        if(token=="")
        {
            sendError(res, 401, "Wrong username or password");
            return;
        }
        User* u=auth->getUser(token);
        sendOk(res, "\"token\":"+jsonText(token)+",\"user\":"+userJson(*u));
    });

    app.Post("/api/auth/logout", [auth, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        auth->logout(req.get_header_value("X-Session"));
        sendOk(res, "");
    });

    app.Get("/api/me", [db, auth, groups, queue](const httplib::Request& req, httplib::Response& res)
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
            list+="{\"id\":"+to_string(g->id)+",\"name\":"+jsonText(g->name)+"}";
        }
        sendOk(res, "\"user\":"+userJson(*u)+",\"groups\":["+list+"]");
    });
}
