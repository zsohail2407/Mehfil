#pragma once
#include <string>
#include <fstream>
#include <ctime>
using namespace std;

class EventLog
{
private:
    string path;

public:
    EventLog(const string& path)
    {
        this->path=path;
    }

    bool add(const string& type, int userId, int groupId, string details)
    {
        for (int i=0; i<(int)details.length(); i++)
        {
            if (details[i]=='\n' || details[i]=='\r')
            {
                details[i]=' ';
            }
        }
        ofstream file(path, ios::app);
        file<<time(0)<<"|"<<type<<"|"<<userId<<"|"<<groupId<<"|"<<details<<"\n";
        file.close();
        return !file.fail();
    }
};
