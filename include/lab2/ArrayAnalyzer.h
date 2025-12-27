#pragma once
#include <vector>

struct MinMaxResult
{
    int minValue;
    int maxValue;
    int minIndex;
    int maxIndex;
};

struct AverageResult
{
    int averageValue;
    std::vector<int> indices;
    int count;
};

class ArrayAnalyzer
{
public:
    static MinMaxResult findMinMax(const int *arr, int size);

    static AverageResult findAverage(const int *arr, int size, int minValue, int maxValue);

    static bool isArithmeticProgression(const int *arr, int size, int &difference);

    static void swapElements(int *arr, int index1, int index2);
};
