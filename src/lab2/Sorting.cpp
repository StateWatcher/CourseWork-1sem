#include "lab2/Sorting.h"
#include <algorithm>

void Sorting::bubbleSort(int *arr, int size)
{
    for (int i = 0; i < size - 1; ++i)
    {
        for (int j = 0; j < size - i - 1; ++j)
        {
            if (arr[j] > arr[j + 1])
            {
                std::swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void Sorting::selectionSort(int *arr, int size)
{
    for (int i = 0; i < size - 1; ++i)
    {
        int minIdx = i;
        for (int j = i + 1; j < size; ++j)
        {
            if (arr[j] < arr[minIdx])
            {
                minIdx = j;
            }
        }
        std::swap(arr[i], arr[minIdx]);
    }
}

void Sorting::insertionSort(int *arr, int size)
{
    for (int i = 1; i < size; i++)
    {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void Sorting::shakerSort(int *arr, int size)
{
    int left = 0;
    int right = size - 1;

    while (left <= right)
    {
        for (int i = left; i < right; ++i)
        {
            if (arr[i] > arr[i + 1])
            {
                std::swap(arr[i], arr[i + 1]);
            }
        }
        --right;

        for (int i = right; i > left; --i)
        {
            if (arr[i] < arr[i - 1])
            {
                std::swap(arr[i], arr[i - 1]);
            }
        }
        ++left;
    }
}

void Sorting::quickSort(int *arr, int size)
{
    if (size <= 1)
    {
        return;
    }
    quickSortHelper(arr, 0, size - 1);
}

void Sorting::quickSortHelper(int *arr, int left, int right)
{
    if (left >= right)
    {
        return;
    }

    int l = left;
    int r = right;
    int pivot = arr[(l + r) / 2];

    while (l <= r)
    {
        while (arr[l] < pivot)
        {
            ++l;
        }
        while (arr[r] > pivot)
        {
            --r;
        }

        if (l <= r)
        {
            std::swap(arr[l], arr[r]);
            ++l;
            --r;
        }
    }

    if (left < r)
    {
        quickSortHelper(arr, left, r);
    }
    if (l < right)
    {
        quickSortHelper(arr, l, right);
    }
}
