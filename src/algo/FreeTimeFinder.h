#pragma once
#include "ds/DynamicArray.h"
using namespace std;

struct TimeSlot
{
    long long start;
    long long end;
    bool operator<(const TimeSlot& other) const
    {
        if(start!=other.start)
        {
            return start<other.start;
        }
        return end<other.end;
    }
};

DynamicArray<TimeSlot> mergeSlots(DynamicArray<TimeSlot> slots);
DynamicArray<TimeSlot> commonSlots(const DynamicArray<TimeSlot>& a, const DynamicArray<TimeSlot>& b);
DynamicArray<TimeSlot> findFreeTime(const DynamicArray<DynamicArray<TimeSlot>>& everyone, long long minMinutes);
