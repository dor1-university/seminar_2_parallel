#include "RecordBook.hpp"
#include <iostream>
#include <numeric>

RecordBook::RecordBook(const std::string& number) : number_(number) {}

void RecordBook::addGrade(double g) {
    if (g >= 0.0 && g <= 5.0)
        grades_.push_back(g);
}

double RecordBook::average() const {
    if (grades_.empty()) return 0.0;
    return std::accumulate(grades_.begin(), grades_.end(), 0.0) / grades_.size();
}

void RecordBook::printGrades() const {
    std::cout << "  Зачётка " << number_ << ": ";
    for (size_t i = 0; i < grades_.size(); ++i)
        std::cout << (i ? ", " : "") << grades_[i];
    std::cout << "\n";
}

const std::string& RecordBook::getNumber() const {
    return number_;
}

const std::vector<double>& RecordBook::getGrades() const {
    return grades_;
}
