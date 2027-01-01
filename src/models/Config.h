#pragma once
#include "models/Constants.h"

struct Config
{
    int nudgeLimit;
    int nudgeHours;
    int maxMembers;
    int maxGroups;
    int spotsShown;
    int undoMinutes;
    int archiveDays;
    int lockMode;
    int googleOn;
    int googleLimit;
    int travelCacheDays;

    Config()
    {
        nudgeLimit=5;
        nudgeHours=24;
        maxMembers=MAX_MEMBERS;
        maxGroups=10;
        spotsShown=5;
        undoMinutes=5;
        archiveDays=30;
        lockMode=0;
        googleOn=1;
        googleLimit=100;
        travelCacheDays=30;
    }
};
