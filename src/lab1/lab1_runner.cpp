#include "Menu.h"
#include "lab1/binary-utils.h"

void runLab1()
{
    Menu lab1Menu("Лаб 1: Двоичное представление");

    lab1Menu.addOption("Размеры типов данных", task1);
    lab1Menu.addOption("Двоичное представление int", task2);
    lab1Menu.addOption("Двоичное представление float", task3);
    lab1Menu.addOption("Двоичное представление double", task4);
    lab1Menu.addOption("Замена бита в числе", task5);
    lab1Menu.addOption("Поменять местами части мантиссы double", task6);

    lab1Menu.run();
}
