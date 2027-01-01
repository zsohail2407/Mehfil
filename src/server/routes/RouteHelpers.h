#pragma once
#include "httplib.h"
#include <string>
#include "models/Config.h"
#include "models/User.h"
#include "services/AuthService.h"
#include "utils/Json.h"
using namespace std;

inline void sendOk(httplib::Response& res, const string& fields)
{
    string reply="{\"ok\":true";
    if(fields!="")
    {
        reply+=","+fields;
    }
    res.set_content(reply+"}", "application/json");
}

inline void sendError(httplib::Response& res, int status, const string& message)
{
    res.status=status;
    res.set_content("{\"ok\":false,\"error\":"+jsonText(message)+"}", "application/json");
}

inline bool isLocked(const Config& config, bool isChange, httplib::Response& res)
{
    if(config.lockMode==2)
    {
        sendError(res, 503, "Mehfil is paused right now");
        return true;
    }
    if(config.lockMode==1 && isChange)
    {
        sendError(res, 423, "Mehfil is read-only right now");
        return true;
    }
    return false;
}

inline string userJson(const User& u)
{
    return "{\"id\":"+to_string(u.id)+",\"username\":"+jsonText(u.username)+",\"homeArea\":"+to_string(u.homeArea)+"}";
}

inline User* checkLogin(Database* db, AuthService* auth, bool isChange, const httplib::Request& req, httplib::Response& res)
{
    if(isLocked(db->config, isChange, res))
    {
        return nullptr;
    }
    User* u=auth->getUser(req.get_header_value("X-Session"));
    if(u==nullptr)
    {
        sendError(res, 401, "Please log in");
    }
    return u;
}
