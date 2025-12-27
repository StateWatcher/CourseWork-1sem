#include "lab2/Array.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

Array::Array(int arraySize) : size(arraySize)
{
    data = new int[size];
    for (int i = 0; i < size; i++)
    {
        data[i] = 0;
    }
}

Array::~Array()
{
    delete[] data;
}

Array::Array(const Array &other) : size(other.size)
{
    data = new int[size];
    for (int i = 0; i < size; i++)
    {
        data[i] = other.data[i];
    }
}

Array &Array::operator=(const Array &other)
{
    if (this != &other)
    {
        delete[] data;

        size = other.size;
        data = new int[size];

        for (int i = 0; i < size; i++)
        {
            data[i] = other.data[i];
        }
    }
    return *this;
}

void Array::fillRandom(int minValue, int maxValue)
{
    static bool seeded = false;
    if (!seeded)
    {
        srand(static_cast<unsigned>(time(nullptr)));
        seeded = true;
    }

    for (int i = 0; i < size; i++)
    {
        data[i] = minValue + rand() % (maxValue - minValue + 1);
    }
}

void Array::print() const
{
    std::cout << "Массив: ";
    for (int i = 0; i < size; i++)
    {
        std::cout << data[i];
        if (i < size - 1)
        {
            std::cout << ", ";
        }
    }
    std::cout << std::endl;
}

int Array::getSize() const
{
    return size;
}

int &Array::operator[](int index)
{
    return data[index];
}

const int &Array::operator[](int index) const
{
    return data[index];
}

int *Array::getData()
{
    return data;
}

const int *Array::getData() const
{
    return data;
}

Array Array::createCopy() const
{
    Array copy(size);
    for (int i = 0; i < size; i++)
    {
        copy.data[i] = data[i];
    }
    return copy;
}
