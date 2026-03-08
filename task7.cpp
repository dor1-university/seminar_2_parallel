/*
 * Задача 7: Базовый класс Person (имя, виртуальный print), Student, Teacher.
 * vector<Person*>.
 */

#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <numeric>

class Person {
    std::string name_;
public:
    explicit Person(const std::string& name) : name_(name) {}
    virtual void print() const {
        std::cout << "Person: " << name_ << "\n";
    }
    virtual ~Person() = default;
    const std::string& getName() const { return name_; }
};

class Student : public Person {
    std::vector<double> grades_;
public:
    explicit Student(const std::string& name) : Person(name) {}
    void addGrade(double g) { if (g >= 0 && g <= 5) grades_.push_back(g); }
    double average() const {
        if (grades_.empty()) return 0.0;
        double sum = std::accumulate(grades_.begin(), grades_.end(), 0.0);
        return sum / grades_.size();
    }
    void print() const override {
        std::cout << "Student: " << getName() << ", средний балл: " << average() << "\n";
    }
};

class Teacher : public Person {
    std::string discipline_;
public:
    Teacher(const std::string& name, const std::string& discipline)
        : Person(name), discipline_(discipline) {}
    void print() const override {
        std::cout << "Teacher: " << getName() << ", дисциплина: " << discipline_ << "\n";
    }
};

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    std::vector<Person*> people;
    people.push_back(new Student("Иванов"));
    people.push_back(new Teacher("Петрова", "Математика"));
    people.push_back(new Student("Сидоров"));

    static_cast<Student*>(people[0])->addGrade(4.5);
    static_cast<Student*>(people[0])->addGrade(5.0);
    static_cast<Student*>(people[2])->addGrade(3.0);

    for (Person* p : people) {
        p->print();
    }

    for (Person* p : people)
        delete p;
    return 0;
}
