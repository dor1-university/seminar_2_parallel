/*
 * Задача 10: Разделение на .hpp и .cpp.
 * Include guards, forward declarations, inline метод в заголовке.
 */

#ifndef TASK10_EXAMPLE_HPP
#define TASK10_EXAMPLE_HPP

#include <string>
#include <vector>

class Example {
    std::string name_;
    std::vector<double> data_;
public:
    explicit Example(const std::string& name);
    void addValue(double x);
    double average() const;
    // Inline-метод в заголовочном файле
    const std::string& getName() const { return name_; }
};

#endif // TASK10_EXAMPLE_HPP
