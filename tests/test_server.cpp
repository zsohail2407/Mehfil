#include "TestFramework.h"
#include "utils/Json.h"

void testJson()
{
    cout<<"json"<<endl;
    check(jsonText("chai")=="\"chai\"", "puts quotes around text");
    check(jsonText("say \"hi\"")=="\"say \\\"hi\\\"\"", "quotes inside text");
    check(jsonText("a\nb")=="\"a\\nb\"", "new line");
    cout<<endl;
}
