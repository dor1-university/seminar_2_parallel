/*
 * Задача 10: Главный файл — использует класс из .hpp/.cpp.
 */

#include <windows.h>
#include "task10_Example.hpp"
#include <iostream>

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    Example ex("Test");
    ex.addValue(4.0);
    ex.addValue(5.0);
    std::cout << ex.getName() << ": average = " << ex.average() << "\n";
    return 0;
}
