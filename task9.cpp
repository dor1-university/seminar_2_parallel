/*
 * Задача 9: Класс Group (название, vector<Student*>).
 * Агрегация: группа не владеет студентами. Добавление, удаление, среднее по группе.
 */

#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <algorithm>

class RecordBook {
    std::string number_;
    std::vector<double> grades_;
public:
    explicit RecordBook(const std::string& number) : number_(number) {}
    void addGrade(double g) { if (g >= 0 && g <= 5) grades_.push_back(g); }
    double average() const {
        if (grades_.empty()) return 0.0;
        return std::accumulate(grades_.begin(), grades_.end(), 0.0) / grades_.size();
    }
    const std::string& getNumber() const { return number_; }
};

class Student {
    std::string name_;
    RecordBook recordBook_;
public:
    Student(const std::string& name, const std::string& recordNumber)
        : name_(name), recordBook_(recordNumber) {}
    double average() const { return recordBook_.average(); }
    void addGrade(double g) { recordBook_.addGrade(g); }
    const std::string& getName() const { return name_; }
};

class Group {
    std::string name_;
    std::vector<Student*> students_;
public:
    explicit Group(const std::string& name) : name_(name) {}

    void addStudent(Student* s) {
        if (s) students_.push_back(s);
    }

    void removeStudent(Student* s) {
        auto it = std::find(students_.begin(), students_.end(), s);
        if (it != students_.end()) students_.erase(it);
    }

    void removeStudentByName(const std::string& name) {
        auto it = std::find_if(students_.begin(), students_.end(),
            [&name](const Student* s) { return s->getName() == name; });
        if (it != students_.end()) students_.erase(it);
    }

    double groupAverage() const {
        if (students_.empty()) return 0.0;
        double sum = 0.0;
        for (const Student* s : students_) sum += s->average();
        return sum / students_.size();
    }

    void print() const {
        std::cout << "Группа: " << name_ << "\n";
        for (const Student* s : students_)
            std::cout << "  " << s->getName() << " (средний: " << s->average() << ")\n";
    }
};

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    Student* s1 = new Student("Иванов", "001");
    Student* s2 = new Student("Петров", "002");
    s1->addGrade(4.5); s1->addGrade(5.0);
    s2->addGrade(3.0); s2->addGrade(3.5);

    Group g("ИС-21");
    g.addStudent(s1);
    g.addStudent(s2);
    g.print();
    std::cout << "Средний по группе: " << g.groupAverage() << "\n";

    g.removeStudentByName("Петров");
    g.print();

    delete s1;
    delete s2;
    return 0;
}
