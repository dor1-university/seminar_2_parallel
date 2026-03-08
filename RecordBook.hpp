#ifndef RECORDBOOK_HPP
#define RECORDBOOK_HPP

#include <string>
#include <vector>

class RecordBook {
    std::string number_;
    std::vector<double> grades_;
public:
    explicit RecordBook(const std::string& number);
    void addGrade(double g);
    double average() const;
    void printGrades() const;
    const std::string& getNumber() const;
    const std::vector<double>& getGrades() const;
};

#endif
