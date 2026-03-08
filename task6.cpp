/*
 * Задача 6: Класс Student (имя, список оценок).
 * Методы: среднее, добавление оценки, вывод. Конструкторы, explicit.
 */

#include <windows.h>
#include <iostream>
#include <vector>
#include <numeric>
#include <string>

class Student {
    std::string name_;
    std::vector<double> grades_;
public:
    Student() = default;

    explicit Student(const std::string& name) : name_(name) {}

    double average() const {
        if (grades_.empty()) return 0.0;
        double sum = std::accumulate(grades_.begin(), grades_.end(), 0.0);
        return sum / grades_.size();
    }

    void addGrade(double g) {
        if (g >= 0.0 && g <= 5.0)
            grades_.push_back(g);
    }

    void print() const {
        std::cout << "Студент: " << name_ << ", средний балл: " << average();
        if (!grades_.empty()) {
            std::cout << ", оценки: ";
            for (size_t i = 0; i < grades_.size(); ++i)
                std::cout << (i ? ", " : "") << grades_[i];
        }
        std::cout << "\n";
    }

    const std::string& getName() const { return name_; }
};

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    Student s1;
    Student s2("Иванов");
    // Student s3 = "Петров";  // запрещено explicit

    s2.addGrade(4.5);
    s2.addGrade(5.0);
    s2.addGrade(4.0);
    s2.print();

    Student s4("Сидоров");
    s4.addGrade(3.0);
    s4.addGrade(3.5);
    s4.print();

    return 0;
}
