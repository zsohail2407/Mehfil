#pragma once
#include "httplib.h"
#include <cstdlib>
#include <mutex>
#include <string>
#include "server/routes/RouteHelpers.h"
#include "services/AuthService.h"
#include "services/GroupService.h"
#include "services/HangoutService.h"
#include "services/RequestQueue.h"
#include "utils/TimeUtils.h"
using namespace std;

inline string personJson(Database* db, int userId)
{
    string name;
    if(userId!=0)
    {
        name=db->users[userId-1].username;
    }
    return "{\"userId\":"+to_string(userId)+",\"username\":"+jsonText(name)+"}";
}

inline void addHangoutRoutes(httplib::Server& app, Database* db, AuthService* auth, GroupService* groups, HangoutService* hangouts, RequestQueue* queue)
{
    app.Post("/api/groups/:id/hangouts", [db, auth, groups, hangouts, queue](const httplib::Request& req, httplib::Response& res)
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
        int placeId=atoi(req.get_param_value("placeId").c_str());
        long long date=readDate(req.get_param_value("date"));
        bool isTreat=req.get_param_value("isTreat")=="1";
        string error=hangouts->create(u->id, groupId, placeId, date, req.get_param_value("attendees"), isTreat);
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "\"id\":"+to_string(db->hangouts.size()));
    });

    app.Get("/api/groups/:id/timeline", [db, auth, groups, hangouts, queue](const httplib::Request& req, httplib::Response& res)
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
        long long from=0;
        long long to=LAST_DATE;
        if(req.get_param_value("from")!="")
        {
            from=readDate(req.get_param_value("from"));
        }
        if(req.get_param_value("to")!="")
        {
            to=readDate(req.get_param_value("to"));
        }
        if(from<0 || to<0)
        {
            sendError(res, 400, "The date must look like 2027-01-31");
            return;
        }
        DynamicArray<Hangout> all=hangouts->getTimeline(groupId, from, to);
        string list;
        for(int i=0;i<all.size();i++)
        {
            if(i>0)
            {
                list+=",";
            }
            string people;
            for(int j=0;j<all[i].attendeeCount;j++)
            {
                if(j>0)
                {
                    people+=",";
                }
                people+=to_string(all[i].attendees[j]);
            }
            list+="{\"id\":"+to_string(all[i].id)+",\"placeId\":"+to_string(all[i].placeId);
            list+=",\"date\":"+to_string(all[i].date)+",\"attendees\":["+people+"]";
            list+=",\"totalSpent\":"+to_string(hangouts->getTotalSpent(all[i]));
            list+=",\"treatHolder\":"+to_string(all[i].treatUser)+"}";
        }
        sendOk(res, "\"hangouts\":["+list+"]");
    });

    app.Post("/api/hangouts/:id/checkin", [db, auth, hangouts, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, true, req, res);
        if(u==nullptr)
        {
            return;
        }
        string error=hangouts->checkIn(atoi(req.path_params.at("id").c_str()), u->id);
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "");
    });

    app.Get("/api/hangouts/:id/checkins", [db, auth, groups, hangouts, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, false, req, res);
        if(u==nullptr)
        {
            return;
        }
        Hangout* h=hangouts->getHangout(atoi(req.path_params.at("id").c_str()));
        if(h==nullptr || !groups->isMember(h->groupId, u->id))
        {
            sendError(res, 403, "You are not in this group");
            return;
        }
        string home;
        string notYet;
        for(int i=0;i<h->attendeeCount;i++)
        {
            string person=personJson(db, h->attendees[i]);
            if(hangouts->isHome(h->id, h->attendees[i]))
            {
                if(home!="")
                {
                    home+=",";
                }
                home+=person;
            }
            else
            {
                if(notYet!="")
                {
                    notYet+=",";
                }
                notYet+=person;
            }
        }
        sendOk(res, "\"home\":["+home+"],\"notYet\":["+notYet+"]");
    });

    app.Get("/api/groups/:id/treat", [db, auth, groups, hangouts, queue](const httplib::Request& req, httplib::Response& res)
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
        int userId=hangouts->getTreatTurn(groupId);
        sendOk(res, "\"userId\":"+to_string(userId)+",\"username\":"+jsonText(db->users[userId-1].username));
    });

    app.Get("/api/groups/:id/wrapped", [db, auth, groups, hangouts, queue](const httplib::Request& req, httplib::Response& res)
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
        string year=req.get_param_value("year");
        long long from=readDate(year+"-01-01");
        long long to=readDate(year+"-12-31");
        if(from<0 || to<0)
        {
            sendError(res, 400, "The year must look like 2027");
            return;
        }
        Wrapped w=hangouts->getWrapped(groupId, u->id, from, to+DAY-1);
        string fields="\"totalSpent\":"+to_string(w.totalSpent)+",\"hangoutCount\":"+to_string(w.hangoutCount);
        fields+=",\"favouritePlace\":"+to_string(w.favouritePlace);
        fields+=",\"mostFrequentFriend\":"+personJson(db, w.mostFrequentFriend);
        fields+=",\"biggestSpender\":"+personJson(db, w.biggestSpender);
        sendOk(res, fields);
    });
}
