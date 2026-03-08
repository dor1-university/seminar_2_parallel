#include "Student.hpp"
#include <iostream>

Student::Student(const std::string& name, const std::string& recordNumber)
    : Person(name), recordBook_(recordNumber) {}

double Student::average() const {
    return recordBook_.average();
}

void Student::addGrade(double g) {
    recordBook_.addGrade(g);
}

void Student::print() const {
    std::cout << "Student: " << getName() << ", средний балл: " << average() << "\n";
    recordBook_.printGrades();
}

const RecordBook& Student::getRecordBook() const {
    return recordBook_;
}
