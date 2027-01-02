#pragma once
#include <fstream>
#include <string>
#include "ds/Huffman.h"
using namespace std;

struct ArchiveBlock
{
    int kind;
    int groupId;
    int originalSize;
    int size;
};

class Archive
{
private:
    string path;
    Huffman huffman;

public:
    static const int CHAT=1;

    Archive(string filePath)
    {
        path=filePath;
    }

    bool add(int kind, int groupId, string text)
    {
        string data=huffman.compress(text);
        ArchiveBlock block;
        block.kind=kind;
        block.groupId=groupId;
        block.originalSize=(int)text.length();
        block.size=(int)data.length();

        ofstream file(path, ios::binary | ios::app);
        file.write((char*)&block, sizeof(block));
        file.write(data.c_str(), data.length());
        file.close();
        return !file.fail();
    }

    bool read(int kind, int groupId, string& text, int& originalBytes, int& compressedBytes)
    {
        text="";
        originalBytes=0;
        compressedBytes=0;
        ifstream file(path, ios::binary);
        ArchiveBlock block;
        while(file.read((char*)&block, sizeof(block)))
        {
            if(block.kind!=kind || block.groupId!=groupId)
            {
                file.seekg(block.size, ios::cur);
                continue;
            }
            if(block.size<0 || block.size>100000000)
            {
                return false;
            }
            string data(block.size, ' ');
            string part;
            if(!file.read(&data[0], block.size) || !huffman.decompress(data, part))
            {
                return false;
            }
            text+=part;
            originalBytes+=block.originalSize;
            compressedBytes+=block.size;
        }
        return true;
    }
};
