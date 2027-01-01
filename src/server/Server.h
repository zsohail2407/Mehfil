#pragma once
#include "httplib.h"
#include <iostream>
#include <string>
#include "storage/Database.h"
#include "utils/Json.h"
using namespace std;

class Server
{
private:
    Database& db;
    httplib::Server app;

    void addRoutes()
    {
        app.Get("/api/hello", [](const httplib::Request&, httplib::Response& res)
        {
            res.set_content("{\"ok\":true}", "application/json");
        });
    }

public:
    Server(Database& database) : db(database)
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
