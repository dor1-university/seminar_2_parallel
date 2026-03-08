#ifndef TEACHER_HPP
#define TEACHER_HPP

#include "Person.hpp"
#include <string>

class Teacher : public Person {
    std::string discipline_;
public:
    Teacher(const std::string& name, const std::string& discipline);
    void print() const override;
};

#endif
