#pragma once
#include <string>
#include <random>
#include <fstream>
#include <cstdlib>
#include "ds/DynamicArray.h"
using namespace std;

inline string randomCode(int length)
{
    string letters="abcdefghijklmnopqrstuvwxyz0123456789";
    random_device random;
    string code;
    for(int i=0;i<length;i++)
    {
        code+=letters[random()%36];
    }
    return code;
}

inline bool isValidName(const string& name)
{
    if(name.length()<3 || name.length()>29)
    {
        return false;
    }
    for(int i=0;i<(int)name.length();i++)
    {
        char c=name[i];
        bool letter=(c>='a' && c<='z') || (c>='A' && c<='Z');
        bool digit=c>='0' && c<='9';
        if(!letter && !digit && c!='_' && c!='.')
        {
            return false;
        }
    }
    return true;
}

inline DynamicArray<string> split(const string& text, char separator)
{
    DynamicArray<string> parts;
    string part;
    for(int i=0;i<(int)text.length();i++)
    {
        if(text[i]==separator)
        {
            parts.pushBack(part);
            part="";
        }
        else
        {
            part+=text[i];
        }
    }
    parts.pushBack(part);
    return parts;
}

inline DynamicArray<int> splitIds(const string& text, char separator)
{
    DynamicArray<string> parts=split(text, separator);
    DynamicArray<int> ids;
    for(int i=0;i<parts.size();i++)
    {
        int id=atoi(parts[i].c_str());
        if(ids.indexOf(id)==-1)
        {
            ids.pushBack(id);
        }
    }
    return ids;
}

inline string readKey(const string& path, const string& name)
{
    ifstream file(path);
    string line;
    while(getline(file, line))
    {
        if(line.find(name+"=")==0)
        {
            return line.substr(name.length()+1);
        }
    }
    return "";
}
