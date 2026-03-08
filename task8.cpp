/*
 * Задача 8: Класс RecordBook (номер зачётки, список оценок).
 * RecordBook — член Student. Средний балл через RecordBook. Композиция.
 */

#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <numeric>

class RecordBook {
    std::string number_;
    std::vector<double> grades_;
public:
    explicit RecordBook(const std::string& number) : number_(number) {}

    void addGrade(double g) {
        if (g >= 0.0 && g <= 5.0) grades_.push_back(g);
    }

    double average() const {
        if (grades_.empty()) return 0.0;
        double sum = std::accumulate(grades_.begin(), grades_.end(), 0.0);
        return sum / grades_.size();
    }

    void printGrades() const {
        std::cout << "Зачётная книжка " << number_ << ", оценки: ";
        for (size_t i = 0; i < grades_.size(); ++i)
            std::cout << (i ? ", " : "") << grades_[i];
        std::cout << "\n";
    }

    const std::string& getNumber() const { return number_; }
};

class Student {
    std::string name_;
    RecordBook recordBook_;
public:
    Student(const std::string& name, const std::string& recordNumber)
        : name_(name), recordBook_(recordNumber) {}

    double average() const {
        return recordBook_.average();
    }

    void addGrade(double g) {
        recordBook_.addGrade(g);
    }

    void print() const {
        std::cout << "Студент: " << name_ << ", средний балл: " << average() << "\n";
        recordBook_.printGrades();
    }

    const std::string& getName() const { return name_; }
    const RecordBook& getRecordBook() const { return recordBook_; }
};

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    Student s("Иванов", "12345");
    s.addGrade(4.5);
    s.addGrade(5.0);
    s.addGrade(4.0);
    s.print();
    return 0;
}
