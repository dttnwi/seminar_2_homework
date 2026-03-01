#ifndef TEACHER_HPP
#define TEACHER_HPP

#include "Person.hpp"
#include <iostream>
#include <string>
using namespace std;

class Teacher : public Person {
private:
    string discipline;

public:
    Teacher(const string& teacherName, const string& teacherDiscipline);
    void print() const override;
    string getDiscipline() const;
};

#endif