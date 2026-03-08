#ifndef PERSON_HPP
#define PERSON_HPP

#include <string>

class Person {
    std::string name_;
public:
    explicit Person(const std::string& name);
    virtual void print() const;
    virtual ~Person();
    const std::string& getName() const;
};

#endif
