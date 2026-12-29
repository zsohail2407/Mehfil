#include "TestFramework.h"

// naya test banao to us ka naam yahan bhi likho
void testHashTable();
void testStack();

int main()
{
    testHashTable();
    testStack();

    std::cout<<"\nPassed: "<<passed<<"  Failed: "<<failed<<"\n";
    if (failed>0)
    {
        return 1;
    }
    return 0;
}
