#pragma once

class Array
{
private:
    int *data;
    int size;

public:
    Array(int arraySize);

    ~Array();

    Array(const Array &other);

    Array &operator=(const Array &other);

    void fillRandom(int minValue, int maxValue);

    void print() const;

    int getSize() const;

    int &operator[](int index);

    const int &operator[](int index) const;

    int *getData();

    const int *getData() const;

    Array createCopy() const;
};
