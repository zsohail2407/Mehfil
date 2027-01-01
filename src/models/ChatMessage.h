#pragma once

struct ChatMessage
{
    int id;
    int groupId;
    int hangoutId;
    int userId;
    long long time;
    char text[300];
};
