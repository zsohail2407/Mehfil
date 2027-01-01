#pragma once
#include "models/Constants.h"

struct Group
{
    int id;
    char name[40];
    char inviteCode[10];
    int memberCount;
    int members[MAX_MEMBERS];
};
