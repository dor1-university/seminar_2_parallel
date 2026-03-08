#ifndef STUDENT_HPP
#define STUDENT_HPP

#include "Person.hpp"
#include "RecordBook.hpp"

class Student : public Person {
    RecordBook recordBook_;
public:
    Student(const std::string& name, const std::string& recordNumber);
    double average() const;
    void addGrade(double g);
    void print() const override;
    const RecordBook& getRecordBook() const;
};

#endif
