#pragma once

class Sorting
{
public:
    static void bubbleSort(int *arr, int size);

    static void selectionSort(int *arr, int size);

    static void insertionSort(int *arr, int size);

    static void shakerSort(int *arr, int size);

    static void quickSort(int *arr, int size);

private:
    static void quickSortHelper(int *arr, int left, int right);
};
