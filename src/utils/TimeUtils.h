#pragma once
#include <cstdlib>
#include <ctime>
#include <string>
#include "utils/StringUtils.h"
using namespace std;

const long long LAST_DATE=9999999999;
const int DAY=86400;

inline long long readDate(const string& text)
{
    DynamicArray<string> parts=split(text, '-');
    if(text.length()!=10 || parts.size()!=3)
    {
        return -1;
    }
    int month=atoi(parts[1].c_str());
    int day=atoi(parts[2].c_str());
    tm date={};
    date.tm_year=atoi(parts[0].c_str())-1900;
    date.tm_mon=month-1;
    date.tm_mday=day;
    long long result=mktime(&date);
    if(date.tm_mon!=month-1 || date.tm_mday!=day)
    {
        return -1;
    }
    return result;
}
