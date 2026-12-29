#pragma once

#include <iostream>
#include <string>

inline int passed=0;
inline int failed=0;

inline void check(bool ok, const std::string& name)
{
    if (ok)
    {
        passed++;
        std::cout<<"  pass: "<<name<<"\n";
    }
    else
    {
        failed++;
        std::cout<<"  FAIL: "<<name<<"\n";
    }
}
