#include "lab2/ArrayAnalyzer.h"
#include <cmath>

MinMaxResult ArrayAnalyzer::findMinMax(const int *arr, int size)
{
    MinMaxResult result;
    result.minValue = arr[0];
    result.maxValue = arr[0];
    result.minIndex = 0;
    result.maxIndex = 0;

    for (int i = 1; i < size; i++)
    {
        if (arr[i] < result.minValue)
        {
            result.minValue = arr[i];
            result.minIndex = i;
        }
        if (arr[i] > result.maxValue)
        {
            result.maxValue = arr[i];
            result.maxIndex = i;
        }
    }

    return result;
}

AverageResult ArrayAnalyzer::findAverage(const int *arr, int size, int minValue, int maxValue)
{
    AverageResult result;

    double average = (minValue + maxValue) / 2.0;
    result.averageValue = static_cast<int>(round(average));

    result.count = 0;
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == result.averageValue)
        {
            result.indices.push_back(i);
            result.count++;
        }
    }

    return result;
}

bool ArrayAnalyzer::isArithmeticProgression(const int *arr, int size, int &difference)
{
    if (size < 2)
    {
        return true;
    }

    difference = arr[1] - arr[0];

    for (int i = 2; i < size; i++)
    {
        if (arr[i] - arr[i - 1] != difference)
        {
            return false;
        }
    }

    return true;
}

void ArrayAnalyzer::swapElements(int *arr, int index1, int index2)
{
    int temp = arr[index1];
    arr[index1] = arr[index2];
    arr[index2] = temp;
}
