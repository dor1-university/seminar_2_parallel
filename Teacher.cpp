#include "Teacher.hpp"
#include <iostream>

Teacher::Teacher(const std::string& name, const std::string& discipline)
    : Person(name), discipline_(discipline) {}

void Teacher::print() const {
    std::cout << "Teacher: " << getName() << ", дисциплина: " << discipline_ << "\n";
}
