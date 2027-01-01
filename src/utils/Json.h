#pragma once
#include <string>
using namespace std;

inline string jsonText(const string& text)
{
    string result="\"";
    for(int i=0;i<(int)text.length();i++)
    {
        char c=text[i];
        if(c=='"' || c=='\\')
        {
            result+='\\';
            result+=c;
        }
        else if(c=='\n')
        {
            result+="\\n";
        }
        else if(c>=0 && c<32)
        {
            result+=' ';
        }
        else
        {
            result+=c;
        }
    }
    return result+"\"";
}
