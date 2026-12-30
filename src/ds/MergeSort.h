#pragma once
#include "ds/DynamicArray.h"

template <typename T>
void mergeParts(DynamicArray<T>& arr, int left, int mid, int right)
{
    DynamicArray<T> temp;
    int i=left;
    int j=mid+1;
    while(i<=mid && j<=right)
    {
        if(arr[j]<arr[i])
        {
            temp.pushBack(arr[j]);
            j++;
        }
        else
        {
            temp.pushBack(arr[i]);
            i++;
        }
    }
    while(i<=mid)
    {
        temp.pushBack(arr[i]);
        i++;
    }
    while(j<=right)
    {
        temp.pushBack(arr[j]);
        j++;
    }
    for(int a=0;a<temp.size();a++)
    {
        arr[left+a]=temp[a];
    }
}

template <typename T>
void mergeSort(DynamicArray<T>& arr, int left, int right)
{
    if(left>=right)
    {
        return;
    }
    int mid=(left+right)/2;
    mergeSort(arr,left,mid);
    mergeSort(arr,mid+1,right);
    mergeParts(arr,left,mid,right);
}

template <typename T>
void mergeSort(DynamicArray<T>& arr)
{
    mergeSort(arr,0,arr.size()-1);
}
