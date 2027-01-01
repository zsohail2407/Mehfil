#pragma once

struct User
{
    int id;
    char username[30];
    char salt[20];
    char passwordHash[65];
    int homeArea;
};
