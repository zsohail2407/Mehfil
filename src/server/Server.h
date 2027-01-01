#pragma once
#include "httplib.h"
#include <iostream>
#include <mutex>
#include "storage/Database.h"
#include "services/AuthService.h"
#include "server/routes/AuthRoutes.h"
using namespace std;

class Server
{
private:
    Database& db;
    AuthService auth;
    mutex m;
    httplib::Server app;

    void addRoutes()
    {
        addAuthRoutes(app, &db, &auth, &m);
    }

public:
    Server(Database& database) : db(database), auth(database)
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
        cout<<"Mehfil is running at http://localhost:"<<port<<endl;
        return app.listen_after_bind();
    }
};
