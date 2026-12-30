#include "TestFramework.h"
#include "ds/Huffman.h"

void testHuffman()
{
    cout<<"Huffman"<<endl;
    Huffman h;
    string result;

    check(h.compress("")=="" && h.decompress("", result) && result=="", "empty text");

    string small="mehfil";
    check(h.decompress(h.compress(small), result) && result==small, "small text comes back the same");

    string same(500, 'a');
    check(h.decompress(h.compress(same), result) && result==same, "only one letter");

    string allBytes;
    for (int i=0; i<256; i++)
    {
        allBytes+=(char)i;
    }
    check(h.decompress(h.compress(allBytes), result) && result==allBytes, "all 256 byte values");

    string chat;
    for (int i=0; i<300; i++)
    {
        chat+="Zoha: kahan milna hai aaj? message "+to_string(i)+"\n";
    }
    string data=h.compress(chat);
    check(h.decompress(data, result) && result==chat, "long chat comes back the same");
    check(data.length()<chat.length()*3/4, "long chat gets smaller");

    check(!h.decompress("abc", result), "data that is too short");
    check(!h.decompress(data.substr(0, data.length()-10), result), "data with the end missing");
}
