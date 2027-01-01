#pragma once

struct Payment
{
    int id;
    int fromUser;
    int toUser;
    int groupId;
    int amount;
    long long time;
    bool confirmed;
};
