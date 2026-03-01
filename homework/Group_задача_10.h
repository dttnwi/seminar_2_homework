#ifndef GROUP_HPP
#define GROUP_HPP

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// forward declaration - минимизация зависимостей
class Student;

class Group {
private:
    string groupName;
    vector<Student*> students;

public:
    Group(const string& name);
    ~Group();

    void addStudent(Student* student);
    void removeStudent(const string& studentName);
    void removeStudentByIndex(int index);
    double calculateGroupAverage() const;
    void printGroup() const;
    int getSize() const;
    Student* getStudent(int index) const;
    string getGroupName() const;
};

#endif