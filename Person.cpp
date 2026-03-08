#include "Person.hpp"
#include <iostream>

Person::Person(const std::string& name) : name_(name) {}

void Person::print() const {
    std::cout << "Person: " << name_ << "\n";
}

Person::~Person() = default;

const std::string& Person::getName() const {
    return name_;
}
