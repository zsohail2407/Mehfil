#pragma once
#include "httplib.h"
#include <cstdlib>
#include <mutex>
#include <string>
#include "server/routes/RouteHelpers.h"
#include "services/AuthService.h"
using namespace std;

inline void addAuthRoutes(httplib::Server& app, Database* db, AuthService* auth, mutex* m)
{
    app.Post("/api/auth/signup", [db, auth, m](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<mutex> lock(*m);
        if(isLocked(db->config, true, res))
        {
            return;
        }
        string username=req.get_param_value("username");
        string password=req.get_param_value("password");
        int homeArea=atoi(req.get_param_value("homeArea").c_str());
        string error=auth->signup(username, password, homeArea);
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "\"id\":"+to_string(db->users.size()));
    });

    app.Post("/api/auth/login", [db, auth, m](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<mutex> lock(*m);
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

    app.Post("/api/auth/logout", [auth, m](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<mutex> lock(*m);
        auth->logout(req.get_header_value("X-Session"));
        sendOk(res, "");
    });

    app.Get("/api/me", [db, auth, m](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<mutex> lock(*m);
        if(isLocked(db->config, false, res))
        {
            return;
        }
        User* u=auth->getUser(req.get_header_value("X-Session"));
        if(u==nullptr)
        {
            sendError(res, 401, "Please log in");
            return;
        }
        string groups;
        for(int i=0;i<db->groups.size();i++)
        {
            Group& g=db->groups[i];
            for(int j=0;j<g.memberCount;j++)
            {
                if(g.members[j]==u->id)
                {
                    if(groups!="")
                    {
                        groups+=",";
                    }
                    groups+="{\"id\":"+to_string(g.id)+",\"name\":"+jsonText(g.name)+"}";
                }
            }
        }
        sendOk(res, "\"user\":"+userJson(*u)+",\"groups\":["+groups+"]");
    });
}
