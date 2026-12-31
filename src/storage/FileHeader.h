#pragma once
#include <cstring>

const int FILE_VERSION=1;

struct FileHeader
{
    char name[4];
    int version;
    int count;
    int recordSize;

    FileHeader()
    {
        memcpy(name, "MHFL", 4);
        version=FILE_VERSION;
        count=0;
        recordSize=0;
    }

    bool isValid(int size) const
    {
        return memcmp(name, "MHFL", 4)==0 && version==FILE_VERSION && count>=0 && recordSize==size;
    }
};

static_assert(sizeof(FileHeader)==16, "The header must be 16 bytes");
