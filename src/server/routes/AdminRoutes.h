#pragma once
#include "httplib.h"
#include <mutex>
#include <string>
#include "server/routes/RouteHelpers.h"
#include "services/AdminService.h"
#include "services/ChatService.h"
#include "services/RequestQueue.h"
using namespace std;

inline bool checkAdmin(AdminService* admin, const httplib::Request& req, httplib::Response& res)
{
    if(!admin->isAdmin(req.get_param_value("adminKey")))
    {
        sendError(res, 403, "Wrong admin key");
        return false;
    }
    return true;
}

inline void addAdminRoutes(httplib::Server& app, Database* db, AdminService* admin, ChatService* chat, RequestQueue* queue)
{
    app.Get("/admin/config", [db, admin, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        if(!checkAdmin(admin, req, res))
        {
            return;
        }
        Config& c=db->config;
        string fields="\"nudgeLimit\":"+to_string(c.nudgeLimit);
        fields+=",\"nudgeHours\":"+to_string(c.nudgeHours);
        fields+=",\"maxMembers\":"+to_string(c.maxMembers);
        fields+=",\"maxGroups\":"+to_string(c.maxGroups);
        fields+=",\"spotsShown\":"+to_string(c.spotsShown);
        fields+=",\"undoMinutes\":"+to_string(c.undoMinutes);
        fields+=",\"archiveDays\":"+to_string(c.archiveDays);
        fields+=",\"lockMode\":"+to_string(c.lockMode);
        fields+=",\"googleOn\":"+to_string(c.googleOn);
        fields+=",\"googleLimit\":"+to_string(c.googleLimit);
        fields+=",\"travelCacheDays\":"+to_string(c.travelCacheDays);
        sendOk(res, fields);
    });

    app.Put("/admin/config", [admin, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        if(!checkAdmin(admin, req, res))
        {
            return;
        }
        string error=admin->change(req.get_param_value("field"), req.get_param_value("value"));
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "");
    });

    app.Post("/admin/archive", [admin, chat, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        if(!checkAdmin(admin, req, res))
        {
            return;
        }
        int count=chat->archiveOld();
        if(count==-1)
        {
            sendError(res, 500, "Could not archive old chats");
            return;
        }
        sendOk(res, "\"archived\":"+to_string(count));
    });
}
