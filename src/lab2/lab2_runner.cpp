#include "Menu.h"
#include "lab2/TaskManager.h"
#include <iostream>

void runLab2()
{
    TaskManager tasks;

    Menu lab2Menu("Лаб 2: Массивы и сортировки");

    lab2Menu.addOption("Создать массив из 100 элементов", [&tasks]()
                       { tasks.task1(); });

    lab2Menu.addOption("Сравнить сортировки", [&tasks]()
                       { tasks.task2(); });

    lab2Menu.addOption("Найти min и max", [&tasks]()
                       { tasks.task3(); });

    lab2Menu.addOption("Среднее значение min и max", [&tasks]()
                       { tasks.task4(); });

    lab2Menu.addOption("Подсчет элементов < a", [&tasks]()
                       { tasks.task5(); });

    lab2Menu.addOption("Подсчет элементов > b", [&tasks]()
                       { tasks.task6(); });

    lab2Menu.addOption("Бинарный поиск", [&tasks]()
                       { tasks.task7(); });

    lab2Menu.addOption("Обмен элементов", [&tasks]()
                       { tasks.task8(); });

    lab2Menu.addOption("Проверка арифметической прогрессии", [&tasks]()
                       { tasks.task9(); });

    lab2Menu.addOption("Показать массив", [&tasks]()
                       { tasks.displayArray(); });

    lab2Menu.run();
}
