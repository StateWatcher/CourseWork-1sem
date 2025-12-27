#include "lab2/Search.h"

int Search::binarySearchHelper(const int *arr, int value, int start, int end)
{
    if (end >= start)
    {
        int mid = start + (end - start) / 2;

        if (arr[mid] == value)
        {
            return mid;
        }

        if (arr[mid] > value)
        {
            return binarySearchHelper(arr, value, start, mid - 1);
        }

        return binarySearchHelper(arr, value, mid + 1, end);
    }

    return -1;
}

bool Search::binarySearch(const int *arr, int size, int value)
{
    if (size == 0)
    {
        return false;
    }

    int result = binarySearchHelper(arr, value, 0, size - 1);
    return result != -1;
}

bool Search::linearSearch(const int *arr, int size, int value)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == value)
        {
            return true;
        }
    }
    return false;
}

int Search::countLessThan(const int *arr, int size, int value)
{
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        if (arr[i] < value)
        {
            count++;
        }
    }
    return count;
}

int Search::countGreaterThan(const int *arr, int size, int value)
{
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        if (arr[i] > value)
        {
            count++;
        }
    }
    return count;
}
