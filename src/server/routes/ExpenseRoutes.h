#pragma once
#include "httplib.h"
#include <cstdlib>
#include <mutex>
#include <string>
#include "server/routes/RouteHelpers.h"
#include "services/AuthService.h"
#include "services/ExpenseService.h"
#include "services/GroupService.h"
using namespace std;

inline string expenseJson(const Expense& e)
{
    string shares;
    for(int i=0;i<e.shareCount;i++)
    {
        if(i>0)
        {
            shares+=",";
        }
        shares+="{\"userId\":"+to_string(e.shareUsers[i])+",\"amount\":"+to_string(e.shares[i])+"}";
    }
    string reply="{\"id\":"+to_string(e.id)+",\"payerId\":"+to_string(e.payerId);
    reply+=",\"amount\":"+to_string(e.amount)+",\"description\":"+jsonText(e.description);
    reply+=",\"time\":"+to_string(e.time)+",\"version\":"+to_string(e.version);
    return reply+",\"shares\":["+shares+"]}";
}

inline string readExpense(const httplib::Request& req, ExpenseService* expenses, Expense& e)
{
    string description=req.get_param_value("description");
    if(description.length()>59)
    {
        return "The description is too long";
    }
    description.copy(e.description, 59);
    e.categoryId=atoi(req.get_param_value("categoryId").c_str());
    e.hangoutId=atoi(req.get_param_value("hangoutId").c_str());

    string mode=req.get_param_value("mode");
    if(mode=="equal")
    {
        int total=atoi(req.get_param_value("total").c_str());
        return expenses->splitEqual(e, total, req.get_param_value("present"));
    }
    if(mode=="items")
    {
        int taxAndTip=atoi(req.get_param_value("taxAndTip").c_str());
        return expenses->splitItems(e, req.get_param_value("items"), taxAndTip);
    }
    return "The mode must be equal or items";
}

inline void addExpenseRoutes(httplib::Server& app, Database* db, AuthService* auth, GroupService* groups, ExpenseService* expenses, mutex* m)
{
    app.Get("/api/groups/:id/expenses", [db, auth, groups, expenses, m](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<mutex> lock(*m);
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
        DynamicArray<Expense> all=expenses->getGroupExpenses(groupId);
        string list;
        for(int i=0;i<all.size();i++)
        {
            if(i>0)
            {
                list+=",";
            }
            list+=expenseJson(all[i]);
        }
        sendOk(res, "\"expenses\":["+list+"]");
    });

    app.Post("/api/groups/:id/expenses", [db, auth, groups, expenses, m](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<mutex> lock(*m);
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
        Expense e={};
        e.groupId=groupId;
        e.payerId=u->id;
        string error=readExpense(req, expenses, e);
        if(error=="")
        {
            error=expenses->add(e);
        }
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "\"id\":"+to_string(e.id));
    });
}
