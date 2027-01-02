#pragma once
#include <ctime>
#include "ds/HashTable.h"
using namespace std;

class UpdateTracker
{
private:
    HashTable<int, long long> versions;
    long long startVersion;

public:
    UpdateTracker()
    {
        startVersion=time(0);
    }

    long long getVersion(int groupId)
    {
        long long* version=versions.find(groupId);
        if(version==nullptr)
        {
            return startVersion;
        }
        return *version;
    }

    void changed(int groupId)
    {
        versions.insert(groupId, getVersion(groupId)+1);
    }
};
