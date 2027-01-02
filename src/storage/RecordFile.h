#pragma once
#include <string>
#include <fstream>
#include <filesystem>
#include "storage/FileHeader.h"
#include "ds/DynamicArray.h"
using namespace std;

template <typename T>
class RecordFile
{
private:
    string path;
    FileHeader header;
    bool opened;

    long long position(int index) const
    {
        return 16+(long long)index*(int)sizeof(T);
    }

    bool create()
    {
        ofstream file(path, ios::binary);
        file.write((char*)&header, sizeof(header));
        file.close();
        return !file.fail();
    }

public:
    RecordFile(const string& path)
    {
        this->path=path;
        header.recordSize=sizeof(T);
        opened=false;
    }

    bool open()
    {
        opened=false;
        header=FileHeader();
        header.recordSize=sizeof(T);

        if (!filesystem::exists(path))
        {
            opened=create();
            return opened;
        }

        FileHeader temp;
        ifstream file(path, ios::binary);
        if (!file.read((char*)&temp, sizeof(temp)) || !temp.isValid(sizeof(T)))
        {
            return false;
        }
        file.seekg(0, ios::end);
        if (file.tellg()<position(temp.count))
        {
            return false;
        }
        header=temp;
        opened=true;
        return true;
    }

    bool loadAll(DynamicArray<T>& list) const
    {
        list.clear();
        if (!opened)
        {
            return false;
        }
        ifstream file(path, ios::binary);
        file.seekg(position(0));
        for (int i=0; i<header.count; i++)
        {
            T record;
            if (!file.read((char*)&record, sizeof(T)))
            {
                return false;
            }
            list.pushBack(record);
        }
        return true;
    }

    bool read(int index, T& record) const
    {
        if (!opened || index<0 || index>=header.count)
        {
            return false;
        }
        ifstream file(path, ios::binary);
        file.seekg(position(index));
        file.read((char*)&record, sizeof(T));
        return !file.fail();
    }

    bool add(const T& record)
    {
        if (!opened)
        {
            return false;
        }
        fstream file(path, ios::binary | ios::in | ios::out);
        file.seekp(position(header.count));
        file.write((const char*)&record, sizeof(T));
        file.flush();
        if (file.fail())
        {
            return false;
        }

        FileHeader temp=header;
        temp.count++;
        file.seekp(0);
        file.write((char*)&temp, sizeof(temp));
        file.close();
        if (file.fail())
        {
            return false;
        }
        header=temp;
        return true;
    }

    bool update(int index, const T& record)
    {
        if (!opened || index<0 || index>=header.count)
        {
            return false;
        }
        fstream file(path, ios::binary | ios::in | ios::out);
        file.seekp(position(index));
        file.write((const char*)&record, sizeof(T));
        file.close();
        return !file.fail();
    }

    bool replaceAll(const DynamicArray<T>& list)
    {
        if(!opened)
        {
            return false;
        }
        FileHeader temp=header;
        temp.count=list.size();
        string newPath=path+".new";
        ofstream file(newPath, ios::binary);
        file.write((char*)&temp, sizeof(temp));
        for(int i=0;i<list.size();i++)
        {
            file.write((const char*)&list[i], sizeof(T));
        }
        file.close();
        if(file.fail())
        {
            return false;
        }
        filesystem::rename(newPath, path);
        header=temp;
        return true;
    }

    int size() const
    {
        return header.count;
    }
};
