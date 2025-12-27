#include "lab2/TimeHelper.h"
#include <iostream>

void TimeHelper::printTime(double microseconds)
{
    if (microseconds < 1000)
    {
        std::cout << "Время выполнения: " << microseconds << " мкс" << std::endl;
    }
    else if (microseconds < 1000000)
    {
        std::cout << "Время выполнения: " << (microseconds / 1000.0) << " мс" << std::endl;
    }
    else
    {
        std::cout << "Время выполнения: " << (microseconds / 1000000.0) << " с" << std::endl;
    }
}
