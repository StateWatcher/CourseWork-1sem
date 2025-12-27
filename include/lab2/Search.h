#pragma once

class Search
{
private:
    static int binarySearchHelper(const int *arr, int value, int start, int end);

public:
    static bool binarySearch(const int *arr, int size, int value);

    static bool linearSearch(const int *arr, int size, int value);

    static int countLessThan(const int *arr, int size, int value);

    static int countGreaterThan(const int *arr, int size, int value);
};
