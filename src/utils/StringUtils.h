#pragma once
#include <string>
#include <random>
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
        if(!letter && !digit && c!='_')
        {
            return false;
        }
    }
    return true;
}
