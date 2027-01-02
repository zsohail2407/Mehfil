#pragma once
#include <cstdlib>
#include <string>
#include "models/Config.h"
#include "storage/Database.h"
#include "utils/StringUtils.h"
using namespace std;

class AdminService
{
private:
    Database& db;
    string adminKey;

public:
    AdminService(Database& database, string keyPath) : db(database)
    {
        adminKey=readKey(keyPath, "ADMIN_KEY");
    }

    bool isAdmin(string key)
    {
        return adminKey!="" && key==adminKey;
    }

    string change(string field, string text)
    {
        Config c=db.config;
        int* setting=nullptr;
        int smallest=0;
        int biggest=0;
        if(field=="nudgeLimit")
        {
            setting=&c.nudgeLimit;
            biggest=100;
        }
        else if(field=="nudgeHours")
        {
            setting=&c.nudgeHours;
            smallest=1;
            biggest=720;
        }
        else if(field=="maxMembers")
        {
            setting=&c.maxMembers;
            smallest=2;
            biggest=MAX_MEMBERS;
        }
        else if(field=="maxGroups")
        {
            setting=&c.maxGroups;
            smallest=1;
            biggest=100;
        }
        else if(field=="spotsShown")
        {
            setting=&c.spotsShown;
            smallest=1;
            biggest=50;
        }
        else if(field=="undoMinutes")
        {
            setting=&c.undoMinutes;
            biggest=1440;
        }
        else if(field=="archiveDays")
        {
            setting=&c.archiveDays;
            biggest=3650;
        }
        else if(field=="lockMode")
        {
            setting=&c.lockMode;
            biggest=2;
        }
        else if(field=="googleOn")
        {
            setting=&c.googleOn;
            biggest=1;
        }
        else if(field=="googleLimit")
        {
            setting=&c.googleLimit;
            biggest=10000;
        }
        else if(field=="travelCacheDays")
        {
            setting=&c.travelCacheDays;
            biggest=365;
        }
        else
        {
            return "There is no setting called "+field;
        }

        int value=atoi(text.c_str());
        if(to_string(value)!=text || value<smallest || value>biggest)
        {
            return field+" must be a number from "+to_string(smallest)+" to "+to_string(biggest);
        }
        *setting=value;
        if(!db.configFile.update(0, c))
        {
            return "Could not save the setting";
        }
        db.config=c;
        db.log.add("CONFIG_CHANGE", 0, 0, field+"="+text);
        return "";
    }
};
