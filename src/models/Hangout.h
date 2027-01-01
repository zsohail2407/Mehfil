#pragma once
#include "models/Constants.h"

struct Hangout
{
    int id;
    int groupId;
    int placeId;
    long long date;
    int attendeeCount;
    int attendees[MAX_MEMBERS];
    int treatUser;
    int totalSpent;
};
