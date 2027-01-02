#pragma once
#include "httplib.h"
#include <cstdlib>
#include <mutex>
#include <string>
#include "server/routes/RouteHelpers.h"
#include "services/AuthService.h"
#include "services/RequestQueue.h"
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
    reply+=",\"categoryId\":"+to_string(e.categoryId)+",\"hangoutId\":"+to_string(e.hangoutId);
    if(e.deleted)
    {
        reply+=",\"deleted\":true";
    }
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

inline void addExpenseRoutes(httplib::Server& app, Database* db, AuthService* auth, GroupService* groups, ExpenseService* expenses, RequestQueue* queue)
{
    app.Get("/api/groups/:id/expenses", [db, auth, groups, expenses, queue](const httplib::Request& req, httplib::Response& res)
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

    app.Post("/api/groups/:id/expenses", [db, auth, groups, expenses, queue](const httplib::Request& req, httplib::Response& res)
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
        Expense e={};
        e.groupId=groupId;
        e.payerId=u->id;
        string error=readExpense(req, expenses, e);
        if(error=="" && req.get_param_value("force")!="1" && expenses->isDuplicate(e))
        {
            error="DUPLICATE";
        }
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

    app.Put("/api/expenses/:id", [db, auth, groups, expenses, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, true, req, res);
        if(u==nullptr)
        {
            return;
        }
        int oldId=atoi(req.path_params.at("id").c_str());
        Expense* old=expenses->getExpense(oldId);
        if(old==nullptr || !groups->isMember(old->groupId, u->id))
        {
            sendError(res, 403, "You cannot change this expense");
            return;
        }
        Expense e={};
        e.groupId=old->groupId;
        e.payerId=old->payerId;
        string error=readExpense(req, expenses, e);
        if(error=="")
        {
            error=expenses->edit(oldId, e, u->id);
        }
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "\"id\":"+to_string(e.id));
    });

    app.Get("/api/expenses/:id/history", [db, auth, groups, expenses, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, false, req, res);
        if(u==nullptr)
        {
            return;
        }
        int id=atoi(req.path_params.at("id").c_str());
        Expense* e=expenses->getExpense(id);
        if(e==nullptr || !groups->isMember(e->groupId, u->id))
        {
            sendError(res, 403, "You cannot see this expense");
            return;
        }
        DynamicArray<Expense> all=expenses->getHistory(id);
        string list;
        for(int i=0;i<all.size();i++)
        {
            if(i>0)
            {
                list+=",";
            }
            list+=expenseJson(all[i]);
        }
        sendOk(res, "\"versions\":["+list+"]");
    });

    app.Post("/api/expenses/undo", [db, auth, expenses, queue](const httplib::Request& req, httplib::Response& res)
    {
        lock_guard<RequestQueue> lock(*queue);
        User* u=checkLogin(db, auth, true, req, res);
        if(u==nullptr)
        {
            return;
        }
        string error=expenses->undo(u->id);
        if(error!="")
        {
            sendError(res, 400, error);
            return;
        }
        sendOk(res, "");
    });

    app.Get("/api/groups/:id/categories", [db, auth, groups, expenses, queue](const httplib::Request& req, httplib::Response& res)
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
        DynamicArray<Category> all=expenses->getSpending(groupId);
        string list;
        for(int i=0;i<all.size();i++)
        {
            if(i>0)
            {
                list+=",";
            }
            list+="{\"id\":"+to_string(all[i].id)+",\"name\":"+jsonText(all[i].name);
            list+=",\"depth\":"+to_string(all[i].depth)+",\"total\":"+to_string(all[i].total)+"}";
        }
        sendOk(res, "\"tree\":["+list+"]");
    });
}
