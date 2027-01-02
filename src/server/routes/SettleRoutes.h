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
#include "utils/TimeUtils.h"
using namespace std;

inline void addSettleRoutes(httplib::Server& app, Database* db, AuthService* auth, GroupService* groups, SettlementService* settlement, RequestQueue* queue)
{
    app.Get("/api/groups/:id/balances", [db, auth, groups, settlement, queue](const httplib::Request& req, httplib::Response& res)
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
        long long until=LAST_DATE;
        if(req.get_param_value("date")!="")
        {
            long long date=readDate(req.get_param_value("date"));
            if(date<0)
            {
                sendError(res, 400, "The date must look like 2027-01-31");
                return;
            }
            until=date+DAY-1;
        }
        DynamicArray<Balance> all=settlement->getBalances(groupId, until);
        string list;
        for(int i=0;i<all.size();i++)
        {
            if(i>0)
            {
                list+=",";
            }
            list+="{\"userId\":"+to_string(all[i].userId)+",\"amount\":"+to_string(all[i].amount)+"}";
        }
        sendOk(res, "\"balances\":["+list+"]");
    });

    app.Get("/api/groups/:id/settle", [db, auth, groups, settlement, queue](const httplib::Request& req, httplib::Response& res)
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
        DynamicArray<Transfer> all=settlement->getTransfers(groupId);
        string list;
        for(int i=0;i<all.size();i++)
        {
            if(i>0)
            {
                list+=",";
            }
            list+="{\"from\":"+to_string(all[i].from)+",\"to\":"+to_string(all[i].to);
            list+=",\"amount\":"+to_string(all[i].amount)+"}";
        }
        DynamicArray<Cycle> found=settlement->getCycles(groupId);
        string cycles;
        for(int i=0;i<found.size();i++)
        {
            if(i>0)
            {
                cycles+=",";
            }
            string ids;
            for(int j=0;j<found[i].users.size();j++)
            {
                if(j>0)
                {
                    ids+=",";
                }
                ids+=to_string(found[i].users[j]);
            }
            cycles+="{\"users\":["+ids+"],\"amount\":"+to_string(found[i].amount)+"}";
        }
        sendOk(res, "\"transfers\":["+list+"],\"cycles\":["+cycles+"]");
    });

    app.Post("/api/payments", [db, auth, settlement, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, true, req, res);
        if(u==nullptr)
        {
            return;
        }
        int toUser=atoi(req.get_param_value("toUser").c_str());
        int groupId=atoi(req.get_param_value("groupId").c_str());
        int amount=atoi(req.get_param_value("amount").c_str());
        string error=settlement->pay(u->id, toUser, groupId, amount);
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "\"id\":"+to_string(db->payments.size()));
    });

    app.Post("/api/payments/:id/confirm", [db, auth, settlement, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, true, req, res);
        if(u==nullptr)
        {
            return;
        }
        int id=atoi(req.path_params.at("id").c_str());
        string error=settlement->confirm(id, u->id);
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "");
    });

    app.Get("/api/me/payments", [db, auth, settlement, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, false, req, res);
        if(u==nullptr)
        {
            return;
        }
        DynamicArray<Payment> all=settlement->getWaiting(u->id);
        string list;
        for(int i=0;i<all.size();i++)
        {
            if(i>0)
            {
                list+=",";
            }
            list+="{\"id\":"+to_string(all[i].id)+",\"fromUser\":"+to_string(all[i].fromUser);
            list+=",\"username\":"+jsonText(db->users[all[i].fromUser-1].username);
            list+=",\"groupId\":"+to_string(all[i].groupId)+",\"amount\":"+to_string(all[i].amount);
            list+=",\"time\":"+to_string(all[i].time)+"}";
        }
        sendOk(res, "\"payments\":["+list+"]");
    });

    app.Get("/api/me/settle", [db, auth, settlement, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, false, req, res);
        if(u==nullptr)
        {
            return;
        }
        DynamicArray<Transfer> all=settlement->getAllDebts(u->id);
        string list;
        for(int i=0;i<all.size();i++)
        {
            int friendId=all[i].to;
            if(friendId==u->id)
            {
                friendId=all[i].from;
            }
            if(i>0)
            {
                list+=",";
            }
            list+="{\"from\":"+to_string(all[i].from)+",\"to\":"+to_string(all[i].to);
            list+=",\"username\":"+jsonText(db->users[friendId-1].username);
            list+=",\"amount\":"+to_string(all[i].amount)+"}";
        }
        sendOk(res, "\"debts\":["+list+"]");
    });

    app.Post("/api/nudge", [db, auth, settlement, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, true, req, res);
        if(u==nullptr)
        {
            return;
        }
        if(settlement->getNudgesLeft(u->id)==0)
        {
            string hours=to_string(settlement->getHoursToWait(u->id));
            sendError(res, 429, "You have used all your nudges, try again in "+hours+" hours");
            return;
        }
        string error=settlement->nudge(u->id, atoi(req.get_param_value("toUser").c_str()));
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "\"remaining\":"+to_string(settlement->getNudgesLeft(u->id)));
    });

    app.Get("/api/me/nudges", [db, auth, settlement, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, false, req, res);
        if(u==nullptr)
        {
            return;
        }
        DynamicArray<Nudge> all=settlement->getNudges(u->id);
        string list;
        for(int i=0;i<all.size();i++)
        {
            if(i>0)
            {
                list+=",";
            }
            list+="{\"fromUser\":"+to_string(all[i].fromUser);
            list+=",\"username\":"+jsonText(db->users[all[i].fromUser-1].username);
            list+=",\"time\":"+to_string(all[i].time)+"}";
        }
        sendOk(res, "\"nudges\":["+list+"]");
    });
}
