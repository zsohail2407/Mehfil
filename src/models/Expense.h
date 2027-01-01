#pragma once
#include "models/Constants.h"

struct Expense
{
    int id;
    int groupId;
    int hangoutId;
    int payerId;
    int amount;
    char description[60];
    int categoryId;
    long long time;
    int previousId;
    int version;
    bool deleted;
    int shareCount;
    int shareUsers[MAX_MEMBERS];
    int shares[MAX_MEMBERS];
};
