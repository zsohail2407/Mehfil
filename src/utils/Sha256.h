#pragma once
#include <string>
#include <openssl/sha.h>
using namespace std;

inline string sha256(const string& text)
{
    unsigned char hash[32];
    SHA256((const unsigned char*)text.c_str(), text.length(), hash);
    string letters="0123456789abcdef";
    string result;
    for(int i=0;i<32;i++)
    {
        result+=letters[hash[i]/16];
        result+=letters[hash[i]%16];
    }
    return result;
}
