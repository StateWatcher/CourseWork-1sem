#pragma once
#include <string>

std::string intToBinaryString(int intNum);
std::string floatToBinaryString(float floatNum);
std::string doubleToBinaryString(double doubleNum);
int changeBitInt(int number, int bitPosition, int newValue);
float changeBitFloat(float number, int bitPosition, int newValue);
double changeBitDouble(double number, int bitPosition, int newValue);
double swapMantissaParts(double number);

void task1();
void task2();
void task3();
void task4();
void task5();
void task6();
