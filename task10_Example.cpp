#include "task10_Example.hpp"
#include <numeric>

Example::Example(const std::string& name) : name_(name) {}

void Example::addValue(double x) {
    data_.push_back(x);
}

double Example::average() const {
    if (data_.empty()) return 0.0;
    return std::accumulate(data_.begin(), data_.end(), 0.0) / data_.size();
}
