#include "lab1/binary-utils.h"
#include <iostream>

std::string intToBinaryString(int intNum)
{
    std::string binaryString;
    unsigned int mask = 1u << 31;

    for (int bit = 0; bit < 32; bit++)
    {
        binaryString += (intNum & mask ? '1' : '0');
        mask >>= 1;
    }

    return binaryString;
}

std::string floatToBinaryString(float floatNum)
{
    union
    {
        float floatRepresentation;
        unsigned int intRepresentation;
    } floatToInt;
    floatToInt.floatRepresentation = floatNum;

    std::string binaryString;
    unsigned int mask = 1u << 31;

    for (int bit = 0; bit < 32; bit++)
    {
        binaryString += (floatToInt.intRepresentation & mask ? '1' : '0');
        mask >>= 1;
    }

    return binaryString;
}

std::string doubleToBinaryString(double doubleNum)
{
    union
    {
        double doubleRepresentation;
        unsigned long long intRepresentation;
    } doubleToInt;

    doubleToInt.doubleRepresentation = doubleNum;

    std::string binaryString;
    unsigned long long mask = 1ULL << 63;

    for (int bit = 0; bit < 64; bit++)
    {
        binaryString += (doubleToInt.intRepresentation & mask ? '1' : '0');
        mask >>= 1;
    }

    return binaryString;
}

int changeBitInt(int number, int bitPosition, int newValue)
{
    int realPosition = 31 - bitPosition;
    unsigned int mask = 1u << realPosition;

    if (newValue == 1)
    {
        number |= mask;
    }
    else
    {
        number &= ~mask;
    }

    return number;
}

float changeBitFloat(float number, int bitPosition, int newValue)
{
    union
    {
        float floatRepresentation;
        unsigned int intRepresentation;
    } floatToInt;

    floatToInt.floatRepresentation = number;

    int realPosition = 31 - bitPosition;
    unsigned int mask = 1u << realPosition;

    if (newValue == 1)
    {
        floatToInt.intRepresentation |= mask;
    }
    else
    {
        floatToInt.intRepresentation &= ~mask;
    }

    return floatToInt.floatRepresentation;
}

double changeBitDouble(double number, int bitPosition, int newValue)
{
    union
    {
        double doubleRepresentation;
        unsigned long long intRepresentation;
    } doubleToInt;

    doubleToInt.doubleRepresentation = number;

    int realPosition = 63 - bitPosition;
    unsigned long long mask = 1ULL << realPosition;

    if (newValue == 1)
    {
        doubleToInt.intRepresentation |= mask;
    }
    else
    {
        doubleToInt.intRepresentation &= ~mask;
    }

    return doubleToInt.doubleRepresentation;
}

double swapMantissaParts(double number)
{
    union
    {
        double doubleRepresentation;
        unsigned long long intRepresentation;
    } doubleToInt;
    doubleToInt.doubleRepresentation = number;
    unsigned long long baseMask = (1ULL << 26) - 1;
    unsigned long long lowMantissaMask = baseMask;
    unsigned long long highMantissaMask = baseMask << 26;
    unsigned long long signAndExponentMask = ((1ULL << 12) - 1) << 52;
    unsigned long long highPart = (doubleToInt.intRepresentation & highMantissaMask) >> 26;
    unsigned long long lowPart = (doubleToInt.intRepresentation & lowMantissaMask);
    unsigned long long signAndExponent = doubleToInt.intRepresentation & signAndExponentMask;
    doubleToInt.intRepresentation = signAndExponent | (lowPart << 26) | highPart;

    return doubleToInt.doubleRepresentation;
}

void task1()
{
    std::cout << "int занимает в памяти " << sizeof(int) << " байта\n";
    std::cout << "short int занимает в памяти " << sizeof(short int) << " байта\n";
    std::cout << "long int занимает в памяти " << sizeof(long int) << " байт\n";
    std::cout << "float занимает в памяти " << sizeof(float) << " байта\n";
    std::cout << "double занимает в памяти " << sizeof(double) << " байт\n";
    std::cout << "long double занимает в памяти " << sizeof(long double) << " байт\n";
    std::cout << "char занимает в памяти " << sizeof(char) << " байт\n";
    std::cout << "bool занимает в памяти " << sizeof(bool) << " байт\n\n";
}

void task2()
{
    int inputValue;
    std::cout << "\nВведите int число в десятичной системе счисления: ";
    std::cin >> inputValue;
    std::string binaryString = intToBinaryString(inputValue);
    std::cout << "\n\n"
              << binaryString.substr(0, 1) << " " << binaryString.substr(1, 3) << " ";
    for (int i = 4; i < 29; i += 4)
    {
        std::cout << binaryString.substr(i, 4) << " ";
    }
    std::cout << "\n\n";
}

void task3()
{
    float inputValue;
    std::cout << "\nВведите float число в десятичной системе счисления: ";
    std::cin >> inputValue;
    std::string binaryString = floatToBinaryString(inputValue);
    std::cout << "\n\n"
              << binaryString.substr(0, 1) << " "
              << binaryString.substr(1, 8) << " "
              << binaryString.substr(9, 23) << "\n\n";
}

void task4()
{
    double inputValue;
    std::cout << "\nВведите double число в десятичной системе счисления: ";
    std::cin >> inputValue;
    std::string binaryString = doubleToBinaryString(inputValue);
    std::cout << "\n\n"
              << binaryString.substr(0, 1) << " "
              << binaryString.substr(1, 11) << " "
              << binaryString.substr(12, 52) << "\n\n";
}

void task5()
{
    int dataType;
    std::cout << "\nВыберите тип данных:\n"
              << "1. int\n"
              << "2. float\n"
              << "3. double\n"
              << "Ваш выбор: ";
    std::cin >> dataType;

    if (dataType == 1)
    {
        int inputValue;
        std::cout << "Введите int число: ";
        std::cin >> inputValue;

        std::string binaryBefore = intToBinaryString(inputValue);
        std::cout << "\nИсходное представление:\n"
                  << binaryBefore << "\n";

        int bitPosition, newValue;
        std::cout << "\nВведите индекс бита (0-31, слева направо): ";
        std::cin >> bitPosition;
        std::cout << "Введите новое значение бита (0 или 1): ";
        std::cin >> newValue;

        int result = changeBitInt(inputValue, bitPosition, newValue);

        std::string binaryAfter = intToBinaryString(result);
        std::cout << "\nНовое представление:\n"
                  << binaryAfter << "\n";
        std::cout << "\nИсходное число: " << inputValue << "\n";
        std::cout << "Новое число: " << result << "\n\n";
    }
    else if (dataType == 2)
    {
        float inputValue;
        std::cout << "Введите float число: ";
        std::cin >> inputValue;

        std::string binaryBefore = floatToBinaryString(inputValue);
        std::cout << "\nИсходное представление:\n";
        std::cout << binaryBefore.substr(0, 1) << " "
                  << binaryBefore.substr(1, 8) << " "
                  << binaryBefore.substr(9, 23) << "\n";

        int bitPosition, newValue;
        std::cout << "\nВведите индекс бита (0-31, слева направо): ";
        std::cin >> bitPosition;
        std::cout << "Введите новое значение бита (0 или 1): ";
        std::cin >> newValue;

        float result = changeBitFloat(inputValue, bitPosition, newValue);

        std::string binaryAfter = floatToBinaryString(result);
        std::cout << "\nНовое представление:\n";
        std::cout << binaryAfter.substr(0, 1) << " "
                  << binaryAfter.substr(1, 8) << " "
                  << binaryAfter.substr(9, 23) << "\n";
        std::cout << "\nИсходное число: " << inputValue << "\n";
        std::cout << "Новое число: " << result << "\n\n";
    }
    else if (dataType == 3)
    {
        double inputValue;
        std::cout << "Введите double число: ";
        std::cin >> inputValue;

        std::string binaryBefore = doubleToBinaryString(inputValue);
        std::cout << "\nИсходное представление:\n";
        std::cout << binaryBefore.substr(0, 1) << " "
                  << binaryBefore.substr(1, 11) << " "
                  << binaryBefore.substr(12, 52) << "\n";

        int bitPosition, newValue;
        std::cout << "\nВведите индекс бита (0-63, слева направо): ";
        std::cin >> bitPosition;
        std::cout << "Введите новое значение бита (0 или 1): ";
        std::cin >> newValue;

        double result = changeBitDouble(inputValue, bitPosition, newValue);

        std::string binaryAfter = doubleToBinaryString(result);
        std::cout << "\nНовое представление:\n";
        std::cout << binaryAfter.substr(0, 1) << " "
                  << binaryAfter.substr(1, 11) << " "
                  << binaryAfter.substr(12, 52) << "\n";
        std::cout << "\nИсходное число: " << inputValue << "\n";
        std::cout << "Новое число: " << result << "\n\n";
    }
    else
    {
        std::cout << "Неверный выбор типа данных!\n\n";
    }
}

void task6()
{
    double inputValue;
    std::cout << "\nВведите double число: ";
    std::cin >> inputValue;
    std::string binaryBefore = doubleToBinaryString(inputValue);
    std::cout << "\nИсходное представление:\n";
    std::cout << binaryBefore.substr(0, 1) << " "
              << binaryBefore.substr(1, 11) << " "
              << binaryBefore.substr(12, 26) << " "
              << binaryBefore.substr(38, 26) << "\n";

    double result = swapMantissaParts(inputValue);

    std::string binaryAfter = doubleToBinaryString(result);
    std::cout << "\nНовое представление:\n";
    std::cout << binaryAfter.substr(0, 1) << " "
              << binaryAfter.substr(1, 11) << " "
              << binaryAfter.substr(12, 26) << " "
              << binaryAfter.substr(38, 26) << "\n\n";
}
