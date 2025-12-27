#include "lab2/TaskManager.h"
#include "lab2/Constants.h"
#include "lab2/Sorting.h"
#include "lab2/Search.h"
#include "lab2/ArrayAnalyzer.h"
#include "lab2/TimeHelper.h"
#include <iostream>
#include <iomanip>

TaskManager::TaskManager() : array(ARRAY_SIZE), arrayInitialized(false), arraySorted(false) {}

void TaskManager::task1()
{
    std::cout << "=== Задание 1: Создание массива ===" << std::endl;
    std::cout << std::endl;

    array.fillRandom(MIN_RANDOM_VALUE, MAX_RANDOM_VALUE);
    arrayInitialized = true;
    arraySorted = false;

    std::cout << "Массив из " << ARRAY_SIZE << " элементов создан!" << std::endl;
    std::cout << "Диапазон значений: от " << MIN_RANDOM_VALUE << " до " << MAX_RANDOM_VALUE << std::endl;
    std::cout << std::endl;

    char choice;
    std::cout << "Вывести массив на экран? (y/n): ";
    std::cin >> choice;
    std::cin.ignore();

    if (choice == 'y' || choice == 'Y')
    {
        array.print();
    }
}

void TaskManager::task2()
{
    if (!arrayInitialized)
    {
        std::cout << "Ошибка: сначала создайте массив (Задание 1)!" << std::endl;
        return;
    }

    std::cout << "=== Задание 2: Сравнение сортировок ===" << std::endl;
    std::cout << std::endl;

    Array copy1 = array.createCopy();
    Array copy2 = array.createCopy();
    Array copy3 = array.createCopy();
    Array copy4 = array.createCopy();
    Array copy5 = array.createCopy();

    std::cout << "Сортировка массива различными алгоритмами..." << std::endl;
    std::cout << std::endl;

    double time1 = TimeHelper::measureTime([&copy1]()
                                           { Sorting::bubbleSort(copy1.getData(), copy1.getSize()); });
    std::cout << "1. Сортировка пузырьком: ";
    TimeHelper::printTime(time1);

    double time2 = TimeHelper::measureTime([&]()
                                           { Sorting::selectionSort(copy2.getData(), copy2.getSize()); });
    std::cout << "2. Сортировка выбором: ";
    TimeHelper::printTime(time2);

    double time3 = TimeHelper::measureTime([&]()
                                           { Sorting::insertionSort(copy3.getData(), copy3.getSize()); });
    std::cout << "3. Сортировка вставками: ";
    TimeHelper::printTime(time3);

    double time4 = TimeHelper::measureTime([&]()
                                           { Sorting::shakerSort(copy4.getData(), copy4.getSize()); });
    std::cout << "4. Шейкерная сортировка: ";
    TimeHelper::printTime(time4);

    double time5 = TimeHelper::measureTime([&]()
                                           { Sorting::quickSort(copy5.getData(), copy5.getSize()); });
    std::cout << "5. Быстрая сортировка: ";
    TimeHelper::printTime(time5);

    std::cout << std::endl;
    char choice;
    std::cout << "Отсортировать основной массив быстрой сортировкой? (y/n): ";
    std::cin >> choice;
    std::cin.ignore();

    if (choice == 'y' || choice == 'Y')
    {
        Sorting::quickSort(array.getData(), array.getSize());
        arraySorted = true;
        std::cout << "Основной массив отсортирован!" << std::endl;
    }
}

void TaskManager::task3()
{
    if (!arrayInitialized)
    {
        std::cout << "Ошибка: сначала создайте массив (Задание 1)!" << std::endl;
        return;
    }

    std::cout << "=== Задание 3: Поиск минимального и максимального элементов ===" << std::endl;
    std::cout << std::endl;

    std::cout << "Поиск в исходном (неотсортированном) массиве:" << std::endl;
    MinMaxResult resultUnsorted;
    double timeUnsorted = TimeHelper::measureTime([&]()
                                                  { resultUnsorted = ArrayAnalyzer::findMinMax(array.getData(), array.getSize()); });

    std::cout << "Минимальный элемент: " << resultUnsorted.minValue
              << " (индекс: " << resultUnsorted.minIndex << ")" << std::endl;
    std::cout << "Максимальный элемент: " << resultUnsorted.maxValue
              << " (индекс: " << resultUnsorted.maxIndex << ")" << std::endl;
    TimeHelper::printTime(timeUnsorted);
    std::cout << std::endl;

    Array sortedCopy = array.createCopy();
    Sorting::quickSort(sortedCopy.getData(), sortedCopy.getSize());

    std::cout << "Поиск в отсортированном массиве:" << std::endl;
    MinMaxResult resultSorted;
    double timeSorted = TimeHelper::measureTime([&]()
                                                { resultSorted = ArrayAnalyzer::findMinMax(sortedCopy.getData(), sortedCopy.getSize()); });

    std::cout << "Минимальный элемент: " << resultSorted.minValue
              << " (индекс: " << resultSorted.minIndex << ")" << std::endl;
    std::cout << "Максимальный элемент: " << resultSorted.maxValue
              << " (индекс: " << resultSorted.maxIndex << ")" << std::endl;
    TimeHelper::printTime(timeSorted);
    std::cout << std::endl;

    std::cout << "Сравнение времени:" << std::endl;
    std::cout << "Неотсортированный массив: ";
    TimeHelper::printTime(timeUnsorted);
    std::cout << "Отсортированный массив: ";
    TimeHelper::printTime(timeSorted);
}

void TaskManager::task4()
{
    if (!arrayInitialized)
    {
        std::cout << "Ошибка: сначала создайте массив (Задание 1)!" << std::endl;
        return;
    }

    std::cout << "=== Задание 4: Среднее значение min и max ===" << std::endl;
    std::cout << std::endl;

    std::cout << "Анализ неотсортированного массива:" << std::endl;
    MinMaxResult minMaxUnsorted = ArrayAnalyzer::findMinMax(array.getData(), array.getSize());
    AverageResult avgUnsorted;
    double timeUnsorted = TimeHelper::measureTime([&]()
                                                  { avgUnsorted = ArrayAnalyzer::findAverage(
                                                        array.getData(),
                                                        array.getSize(),
                                                        minMaxUnsorted.minValue,
                                                        minMaxUnsorted.maxValue); });

    std::cout << "Минимум: " << minMaxUnsorted.minValue << std::endl;
    std::cout << "Максимум: " << minMaxUnsorted.maxValue << std::endl;
    std::cout << "Среднее значение: " << avgUnsorted.averageValue << std::endl;
    std::cout << "Количество элементов равных " << avgUnsorted.averageValue << ": "
              << avgUnsorted.count << std::endl;

    if (avgUnsorted.count > 0)
    {
        std::cout << "Индексы: ";
        for (size_t i = 0; i < avgUnsorted.indices.size(); i++)
        {
            std::cout << avgUnsorted.indices[i];
            if (i < avgUnsorted.indices.size() - 1)
            {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;
    }
    TimeHelper::printTime(timeUnsorted);
    std::cout << std::endl;

    Array sortedCopy = array.createCopy();
    Sorting::quickSort(sortedCopy.getData(), sortedCopy.getSize());

    std::cout << "Анализ отсортированного массива:" << std::endl;
    MinMaxResult minMaxSorted = ArrayAnalyzer::findMinMax(sortedCopy.getData(), sortedCopy.getSize());
    AverageResult avgSorted;
    double timeSorted = TimeHelper::measureTime([&]()
                                                { avgSorted = ArrayAnalyzer::findAverage(
                                                      sortedCopy.getData(),
                                                      sortedCopy.getSize(),
                                                      minMaxSorted.minValue,
                                                      minMaxSorted.maxValue); });

    std::cout << "Минимум: " << minMaxSorted.minValue << std::endl;
    std::cout << "Максимум: " << minMaxSorted.maxValue << std::endl;
    std::cout << "Среднее значение: " << avgSorted.averageValue << std::endl;
    std::cout << "Количество элементов равных " << avgSorted.averageValue << ": "
              << avgSorted.count << std::endl;

    if (avgSorted.count > 0)
    {
        std::cout << "Индексы: ";
        for (size_t i = 0; i < avgSorted.indices.size(); i++)
        {
            std::cout << avgSorted.indices[i];
            if (i < avgSorted.indices.size() - 1)
            {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;
    }
    TimeHelper::printTime(timeSorted);
}

void TaskManager::task5()
{
    if (!arrayInitialized)
    {
        std::cout << "Ошибка: сначала создайте массив (Задание 1)!" << std::endl;
        return;
    }

    if (!arraySorted)
    {
        std::cout << "Внимание: массив не отсортирован!" << std::endl;
        std::cout << "Сортируем массив..." << std::endl;
        Sorting::quickSort(array.getData(), array.getSize());
        arraySorted = true;
    }

    std::cout << "=== Задание 5: Подсчет элементов меньше заданного ===" << std::endl;
    std::cout << std::endl;

    int value;
    std::cout << "Введите число a: ";
    std::cin >> value;
    std::cin.ignore();

    int count = Search::countLessThan(array.getData(), array.getSize(), value);

    std::cout << "Количество элементов меньше " << value << ": " << count << std::endl;
}

void TaskManager::task6()
{
    if (!arrayInitialized)
    {
        std::cout << "Ошибка: сначала создайте массив (Задание 1)!" << std::endl;
        return;
    }

    if (!arraySorted)
    {
        std::cout << "Внимание: массив не отсортирован!" << std::endl;
        std::cout << "Сортируем массив..." << std::endl;
        Sorting::quickSort(array.getData(), array.getSize());
        arraySorted = true;
    }

    std::cout << "=== Задание 6: Подсчет элементов больше заданного ===" << std::endl;
    std::cout << std::endl;

    int value;
    std::cout << "Введите число b: ";
    std::cin >> value;
    std::cin.ignore();

    int count = Search::countGreaterThan(array.getData(), array.getSize(), value);

    std::cout << "Количество элементов больше " << value << ": " << count << std::endl;
}

void TaskManager::task7()
{
    if (!arrayInitialized)
    {
        std::cout << "Ошибка: сначала создайте массив (Задание 1)!" << std::endl;
        return;
    }

    if (!arraySorted)
    {
        std::cout << "Внимание: массив не отсортирован!" << std::endl;
        std::cout << "Сортируем массив..." << std::endl;
        Sorting::quickSort(array.getData(), array.getSize());
        arraySorted = true;
    }

    std::cout << "=== Задание 7: Бинарный поиск ===" << std::endl;
    std::cout << std::endl;

    int value;
    std::cout << "Введите искомое число: ";
    std::cin >> value;
    std::cin.ignore();

    bool foundBinary;
    double timeBinary = TimeHelper::measureTime([&]()
                                                { foundBinary = Search::binarySearch(array.getData(), array.getSize(), value); });

    std::cout << "Бинарный поиск: ";
    if (foundBinary)
    {
        std::cout << "Элемент " << value << " найден!" << std::endl;
    }
    else
    {
        std::cout << "Элемент " << value << " не найден." << std::endl;
    }
    TimeHelper::printTime(timeBinary);
    std::cout << std::endl;

    bool foundLinear;
    double timeLinear = TimeHelper::measureTime([&]()
                                                { foundLinear = Search::linearSearch(array.getData(), array.getSize(), value); });

    std::cout << "Линейный поиск: ";
    if (foundLinear)
    {
        std::cout << "Элемент " << value << " найден!" << std::endl;
    }
    else
    {
        std::cout << "Элемент " << value << " не найден." << std::endl;
    }
    TimeHelper::printTime(timeLinear);
    std::cout << std::endl;

    std::cout << "Сравнение времени:" << std::endl;
    std::cout << "Бинарный поиск: ";
    TimeHelper::printTime(timeBinary);
    std::cout << "Линейный поиск: ";
    TimeHelper::printTime(timeLinear);

    if (timeBinary < timeLinear)
    {
        std::cout << "Бинарный поиск быстрее в "
                  << std::fixed << std::setprecision(2)
                  << (timeLinear / timeBinary) << " раз(а)" << std::endl;
    }
}

void TaskManager::task8()
{
    if (!arrayInitialized)
    {
        std::cout << "Ошибка: сначала создайте массив (Задание 1)!" << std::endl;
        return;
    }

    std::cout << "=== Задание 8: Обмен элементов ===" << std::endl;
    std::cout << std::endl;

    int index1, index2;
    std::cout << "Введите первый индекс (0-" << (ARRAY_SIZE - 1) << "): ";
    std::cin >> index1;
    std::cout << "Введите второй индекс (0-" << (ARRAY_SIZE - 1) << "): ";
    std::cin >> index2;
    std::cin.ignore();

    if (index1 < 0 || index1 >= ARRAY_SIZE || index2 < 0 || index2 >= ARRAY_SIZE)
    {
        std::cout << "Ошибка: индексы вне диапазона!" << std::endl;
        return;
    }

    std::cout << "До обмена: arr[" << index1 << "] = " << array[index1]
              << ", arr[" << index2 << "] = " << array[index2] << std::endl;

    double time = TimeHelper::measureTime([&]()
                                          { ArrayAnalyzer::swapElements(array.getData(), index1, index2); });

    std::cout << "После обмена: arr[" << index1 << "] = " << array[index1]
              << ", arr[" << index2 << "] = " << array[index2] << std::endl;

    std::cout << "Скорость обмена: ";
    TimeHelper::printTime(time);

    arraySorted = false;
}

void TaskManager::task9()
{
    if (!arrayInitialized)
    {
        std::cout << "Ошибка: сначала создайте массив (Задание 1)!" << std::endl;
        return;
    }

    if (!arraySorted)
    {
        std::cout << "Внимание: массив не отсортирован!" << std::endl;
        std::cout << "Сортируем массив..." << std::endl;
        Sorting::quickSort(array.getData(), array.getSize());
        arraySorted = true;
    }

    std::cout << "=== Задание 9: Проверка арифметической прогрессии ===" << std::endl;
    std::cout << std::endl;

    int difference = 0;
    bool isAP = ArrayAnalyzer::isArithmeticProgression(
        array.getData(),
        array.getSize(),
        difference);

    if (isAP)
    {
        std::cout << "Массив образует арифметическую прогрессию!" << std::endl;
        std::cout << "Разность прогрессии: " << difference << std::endl;
    }
    else
    {
        std::cout << "Массив НЕ образует арифметическую прогрессию." << std::endl;
    }
}

void TaskManager::displayArray()
{
    if (!arrayInitialized)
    {
        std::cout << "Ошибка: сначала создайте массив (Задание 1)!" << std::endl;
        return;
    }

    std::cout << "=== Текущий массив ===" << std::endl;
    std::cout << std::endl;
    array.print();
    std::cout << std::endl;
    std::cout << "Статус: " << (arraySorted ? "отсортирован" : "не отсортирован") << std::endl;
}
