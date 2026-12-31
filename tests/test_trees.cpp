#include "TestFramework.h"
#include "ds/Huffman.h"

void testHuffman()
{
    cout<<"huffman"<<endl;
    Huffman h;
    string result;
    h.decompress(h.compress("mehfil"), result);
    check(result=="mehfil", "text comes back the same");
    h.decompress(h.compress("aaaa"), result);
    check(result=="aaaa", "only one letter");

    string chat;
    for (int i=0; i<300; i++)
    {
        chat+="kahan milna hai aaj? ";
    }
    string data=h.compress(chat);
    h.decompress(data, result);
    check(result==chat, "long chat comes back the same");
    check(data.length()<chat.length(), "long chat gets smaller");
    check(!h.decompress("abc", result), "wrong data is refused");
    cout<<endl;
}
