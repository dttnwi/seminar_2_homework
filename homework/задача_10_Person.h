#ifndef PERSON_HPP
#define PERSON_HPP

#include <iostream>
#include <string>
using namespace std;

class Person {
protected:
    string name;

public:
    Person(const string& personName);
    virtual ~Person();
    virtual void print() const;
    string getName() const;
};

#endif