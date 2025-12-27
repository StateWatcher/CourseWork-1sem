#include "Menu.h"

void runLab1();
void runLab2();
void runLab3();
void runLab4();

int main()
{
    Menu mainMenu("Лабораторные работы");

    mainMenu.addOption("Лаб 1: Двоичное представление", runLab1);
    mainMenu.addOption("Лаб 2: Массивы и сортировки", runLab2);
    mainMenu.addOption("Лаб 3: Матрицы", runLab3);
    mainMenu.addOption("Лаб 4: Обработка текста", runLab4);

    mainMenu.run();

    return 0;
}
