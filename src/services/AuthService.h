#pragma once
#include <string>
#include "ds/HashTable.h"
#include "storage/Database.h"
#include "utils/Sha256.h"
#include "utils/StringUtils.h"
using namespace std;

class AuthService
{
private:
    Database& db;
    HashTable<string, int> names;
    HashTable<string, int> sessions;

public:
    AuthService(Database& database) : db(database)
    {
        for(int i=0;i<db.users.size();i++)
        {
            names.insert(db.users[i].username, db.users[i].id);
        }
    }

    string signup(const string& username, const string& password, int homeArea)
    {
        if(!isValidName(username))
        {
            return "Username must be 3 to 29 letters, numbers, . or _";
        }
        if(password.length()<6)
        {
            return "Password must be at least 6 characters";
        }
        if(homeArea<=0)
        {
            return "Please pick your home area";
        }
        if(names.contains(username))
        {
            return "This username is already taken";
        }

        User u={};
        u.id=db.users.size()+1;
        u.homeArea=homeArea;
        string salt=randomCode(16);
        string hash=sha256(salt+password);
        username.copy(u.username, 29);
        salt.copy(u.salt, 19);
        hash.copy(u.passwordHash, 64);

        if(!db.userFile.add(u))
        {
            return "Could not save the user";
        }
        db.users.pushBack(u);
        names.insert(username, u.id);
        return "";
    }

    string login(const string& username, const string& password)
    {
        int* id=names.find(username);
        if(id==nullptr)
        {
            return "";
        }
        User& u=db.users[*id-1];
        if(sha256(u.salt+password)!=u.passwordHash)
        {
            return "";
        }
        string token=randomCode(32);
        sessions.insert(token, u.id);
        return token;
    }

    void logout(const string& token)
    {
        sessions.remove(token);
    }

    User* getUser(const string& token)
    {
        int* id=sessions.find(token);
        if(id==nullptr)
        {
            return nullptr;
        }
        return &db.users[*id-1];
    }
};
