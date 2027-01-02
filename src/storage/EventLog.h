#pragma once
#include <string>
#include <fstream>
#include <ctime>
#include "utils/StringUtils.h"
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

    DynamicArray<string> getLines(const string& type)
    {
        DynamicArray<string> list;
        ifstream file(path);
        string line;
        while(getline(file, line))
        {
            DynamicArray<string> parts=split(line, '|');
            if(parts.size()>=5 && parts[1]==type)
            {
                list.pushBack(line);
            }
        }
        return list;
    }
};
