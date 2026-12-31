#include "algo/FreeTimeFinder.h"
#include "ds/MergeSort.h"

DynamicArray<TimeSlot> mergeSlots(DynamicArray<TimeSlot> slots)
{
    DynamicArray<TimeSlot> result;
    mergeSort(slots);
    for(int i=0;i<slots.size();i++)
    {
        if(slots[i].start>=slots[i].end)
        {
            continue;
        }
        if(!result.isEmpty() && slots[i].start<=result.back().end)
        {
            if(slots[i].end>result.back().end)
            {
                result.back().end=slots[i].end;
            }
        }
        else
        {
            result.pushBack(slots[i]);
        }
    }
    return result;
}

DynamicArray<TimeSlot> commonSlots(const DynamicArray<TimeSlot>& a, const DynamicArray<TimeSlot>& b)
{
    DynamicArray<TimeSlot> result;
    int i=0;
    int j=0;
    while(i<a.size() && j<b.size())
    {
        TimeSlot temp;
        temp.start=a[i].start;
        if(b[j].start>temp.start)
        {
            temp.start=b[j].start;
        }
        temp.end=a[i].end;
        if(b[j].end<temp.end)
        {
            temp.end=b[j].end;
        }
        if(temp.start<temp.end)
        {
            result.pushBack(temp);
        }
        if(a[i].end<b[j].end)
        {
            i++;
        }
        else
        {
            j++;
        }
    }
    return result;
}

DynamicArray<TimeSlot> findFreeTime(const DynamicArray<DynamicArray<TimeSlot>>& everyone, long long minMinutes)
{
    DynamicArray<TimeSlot> result;
    if(everyone.isEmpty())
    {
        return result;
    }
    DynamicArray<TimeSlot> common=mergeSlots(everyone[0]);
    for(int i=1;i<everyone.size();i++)
    {
        common=commonSlots(common,mergeSlots(everyone[i]));
    }
    for(int i=0;i<common.size();i++)
    {
        if(common[i].end-common[i].start>=minMinutes*60)
        {
            result.pushBack(common[i]);
        }
    }
    return result;
}
