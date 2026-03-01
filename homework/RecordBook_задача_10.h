#ifndef RECORDBOOK_HPP
#define RECORDBOOK_HPP

#include <iostream>
#include <vector>
using namespace std;

class RecordBook {
private:
    int bookNumber;
    vector<double> grades;

public:
    RecordBook(int number);

    void addGrade(double grade);
    double calculateAverage() const;
    void printGrades() const;
    int getBookNumber() const;
    const vector<double>& getGrades() const;

    // inline метод
    inline bool hasGrades() const {
        return !grades.empty();
    }
};

#endif