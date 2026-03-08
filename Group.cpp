#include "Group.hpp"
#include <iostream>
#include <algorithm>

Group::Group(const std::string& name) : name_(name) {}

void Group::addStudent(Student* s) {
    if (s)
        students_.push_back(s);
}

void Group::clear() {
    students_.clear();
}

void Group::setName(const std::string& name) {
    name_ = name;
}

bool Group::removeStudentByName(const std::string& name) {
    auto it = std::find_if(students_.begin(), students_.end(),
        [&name](const Student* s) { return s->getName() == name; });
    if (it != students_.end()) {
        students_.erase(it);
        return true;
    }
    return false;
}

void Group::print() const {
    std::cout << "=== Группа: " << name_ << " ===\n";
    for (const Student* s : students_)
        s->print();
}

double Group::groupAverage() const {
    if (students_.empty()) return 0.0;
    double sum = 0.0;
    for (const Student* s : students_)
        sum += s->average();
    return sum / students_.size();
}

void Group::sortByAverage() {
    std::sort(students_.begin(), students_.end(),
        [](const Student* a, const Student* b) {
            if (a->average() != b->average())
                return a->average() > b->average();
            return a->getName() < b->getName();
        });
}

void Group::filterByThreshold(double threshold) {
    auto it = std::remove_if(students_.begin(), students_.end(),
        [threshold](const Student* s) { return s->average() < threshold; });
    students_.erase(it, students_.end());
}

const std::string& Group::getName() const {
    return name_;
}

const std::vector<Student*>& Group::getStudents() const {
    return students_;
}

size_t Group::getStudentCount() const {
    return students_.size();
}
