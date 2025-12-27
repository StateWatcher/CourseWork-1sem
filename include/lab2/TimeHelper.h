#pragma once
#include <chrono>
#include <functional>

class TimeHelper
{
public:
    template <typename Func>
    static double measureTime(Func func)
    {
        auto start = std::chrono::high_resolution_clock::now();
        func();
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::micro> duration = end - start;
        return duration.count();
    }

    static void printTime(double microseconds);
};
