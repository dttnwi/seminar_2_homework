#ifndef STUDENT_HPP
#define STUDENT_HPP

#include "Person.hpp"
#include "RecordBook.hpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// forward declaration для класса Group
class Group;

class Student : public Person {
private:
    RecordBook recordBook;

public:
    Student();
    explicit Student(const string& studentName, int bookNumber);

    void addGrade(double grade);
    double calculateAverage() const;
    void print() const override;
    int getBookNumber() const;
    const vector<double>& getGrades() const;
};

#endif