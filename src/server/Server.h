#pragma once
#include "httplib.h"
#include <iostream>
#include "storage/Database.h"
#include "services/AuthService.h"
#include "services/RequestQueue.h"
#include "services/GroupService.h"
#include "services/ExpenseService.h"
#include "services/SettlementService.h"
#include "services/HangoutService.h"
#include "services/ChatService.h"
#include "services/AdminService.h"
#include "server/routes/AuthRoutes.h"
#include "server/routes/GroupRoutes.h"
#include "server/routes/ExpenseRoutes.h"
#include "server/routes/SettleRoutes.h"
#include "server/routes/HangoutRoutes.h"
#include "server/routes/ChatRoutes.h"
#include "server/routes/AdminRoutes.h"
using namespace std;

class Server
{
private:
    Database& db;
    AuthService auth;
    GroupService groups;
    ExpenseService expenses;
    SettlementService settlement;
    HangoutService hangouts;
    ChatService chat;
    AdminService admin;
    RequestQueue queue;
    httplib::Server app;

    void addRoutes()
    {
        addAuthRoutes(app, &db, &auth, &groups, &queue);
        addGroupRoutes(app, &db, &auth, &groups, &settlement, &queue);
        addExpenseRoutes(app, &db, &auth, &groups, &expenses, &queue);
        addSettleRoutes(app, &db, &auth, &groups, &settlement, &queue);
        addHangoutRoutes(app, &db, &auth, &groups, &hangouts, &queue);
        addChatRoutes(app, &db, &auth, &groups, &chat, &queue);
        addAdminRoutes(app, &db, &admin, &chat, &queue);
    }

public:
    Server(Database& database) : db(database), auth(database), groups(database), expenses(database, groups), settlement(database, groups, expenses), hangouts(database, groups, expenses), chat(database, groups), admin(database, "config/keys.txt")
    {
    }

    bool start(int port)
    {
        if(!app.set_mount_point("/", "web"))
        {
            cout<<"Could not find the web folder"<<endl;
            return false;
        }
        addRoutes();
        //so that 2 servers dont run at the same port
        app.set_socket_options([](socket_t) {});
        if(!app.bind_to_port("127.0.0.1", port))
        {
            cout<<"Port "<<port<<" is already being used"<<endl;
            return false;
        }
        if(chat.archiveOld()==-1)
        {
            cout<<"Could not archive old chats"<<endl;
        }
        cout<<"Mehfil is running at http://localhost:"<<port<<endl;
        return app.listen_after_bind();
    }
};
