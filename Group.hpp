#ifndef GROUP_HPP
#define GROUP_HPP

#include "Student.hpp"
#include <string>
#include <vector>

class Group {
    std::string name_;
    std::vector<Student*> students_;
public:
    explicit Group(const std::string& name);
    void addStudent(Student* s);
    void clear();
    void setName(const std::string& name);
    bool removeStudentByName(const std::string& name);
    void print() const;
    double groupAverage() const;
    void sortByAverage();
    void filterByThreshold(double threshold);
    const std::string& getName() const;
    const std::vector<Student*>& getStudents() const;
    size_t getStudentCount() const;
};

#endif
