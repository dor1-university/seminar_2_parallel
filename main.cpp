/*
 * Задача 11: Многомодульный проект.
 * Демонстрация: создание студентов, группа, вывод, сортировка, фильтрация, сохранение, загрузка.
 * Меню, проверка ввода, поиск по имени, статистика (отличники, риск отчисления).
 */

#include <windows.h>
#include "Person.hpp"
#include "Student.hpp"
#include "Teacher.hpp"
#include "RecordBook.hpp"
#include "Group.hpp"
#include "FileManager.hpp"
#include <iostream>
#include <limits>
#include <iomanip>

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool readDouble(double& val, double minVal, double maxVal) {
    std::cin >> val;
    if (std::cin.fail()) { clearInput(); return false; }
    return val >= minVal && val <= maxVal;
}

Student* findStudentByName(Group& group, const std::string& name) {
    for (Student* s : group.getStudents())
        if (s->getName() == name) return s;
    return nullptr;
}

void printStatistics(const Group& group) {
    int excellent = 0, atRisk = 0;
    for (const Student* s : group.getStudents()) {
        double a = s->average();
        if (a >= 4.5) ++excellent;
        if (a < 3.0) ++atRisk;
    }
    std::cout << "Отличников (>= 4.5): " << excellent << "\n";
    std::cout << "С риском отчисления (< 3.0): " << atRisk << "\n";
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    std::vector<Student*> allStudents;
    Group group("ИС-21");
    const std::string dataFile = "group_data.bin";

    Student* s1 = new Student("Иванов", "001");
    s1->addGrade(4.5); s1->addGrade(5.0); s1->addGrade(4.0);
    Student* s2 = new Student("Петров", "002");
    s2->addGrade(3.0); s2->addGrade(3.5); s2->addGrade(4.0);
    Student* s3 = new Student("Сидорова", "003");
    s3->addGrade(5.0); s3->addGrade(5.0); s3->addGrade(4.5);
    Student* s4 = new Student("Козлов", "004");
    s4->addGrade(2.5); s4->addGrade(2.0); s4->addGrade(3.0);

    allStudents.push_back(s1);
    allStudents.push_back(s2);
    allStudents.push_back(s3);
    allStudents.push_back(s4);

    group.addStudent(s1);
    group.addStudent(s2);
    group.addStudent(s3);
    group.addStudent(s4);

    std::cout << "=== Исходная группа ===\n";
    group.print();
    std::cout << "Средний по группе: " << group.groupAverage() << "\n\n";

    std::cout << "=== После сортировки по среднему баллу ===\n";
    group.sortByAverage();
    group.print();

    std::cout << "=== Статистика ===\n";
    printStatistics(group);

    std::cout << "\n=== Фильтрация (порог 3.0) ===\n";
    group.filterByThreshold(3.0);
    group.print();

    Group fullGroup("ИС-21");
    fullGroup.addStudent(s1); fullGroup.addStudent(s2);
    fullGroup.addStudent(s3); fullGroup.addStudent(s4);

    if (FileManager::saveGroup(fullGroup, dataFile))
        std::cout << "Группа сохранена в " << dataFile << "\n";
    else
        std::cout << "Ошибка сохранения в файл.\n";

    Group loadedGroup("temp");
    std::vector<Student*> loadedStudents;
    if (FileManager::loadGroup(loadedGroup, dataFile, loadedStudents)) {
        std::cout << "\n=== Загрузка из файла ===\n";
        loadedGroup.print();
        for (Student* s : loadedStudents) delete s;
    } else {
        std::cout << "Ошибка загрузки из файла.\n";
    }

    bool running = true;
    while (running) {
        std::cout << "\n--- Меню ---\n"
                  << "1 - Вывод группы\n2 - Сортировка\n3 - Фильтр по порогу\n"
                  << "4 - Поиск по имени\n5 - Статистика\n6 - Выход\nВыбор: ";
        int choice;
        if (!(std::cin >> choice)) { clearInput(); continue; }

        switch (choice) {
            case 1:
                group.print();
                std::cout << "Средний по группе: " << group.groupAverage() << "\n";
                break;
            case 2:
                group.sortByAverage();
                std::cout << "Группа отсортирована.\n";
                group.print();
                break;
            case 3: {
                std::cout << "Порог (0-5): ";
                double th;
                if (readDouble(th, 0, 5)) {
                    group.filterByThreshold(th);
                    std::cout << "После фильтрации:\n";
                    group.print();
                } else std::cout << "Некорректный ввод.\n";
                break;
            }
            case 4: {
                std::cout << "Имя студента: ";
                clearInput();
                std::string name;
                std::getline(std::cin, name);
                Student* found = findStudentByName(group, name);
                if (found) found->print();
                else std::cout << "Студент не найден.\n";
                break;
            }
            case 5:
                printStatistics(group);
                break;
            case 6:
                running = false;
                break;
            default:
                std::cout << "Неверный пункт.\n";
        }
    }

    for (Student* s : allStudents)
        delete s;

    return 0;
}
