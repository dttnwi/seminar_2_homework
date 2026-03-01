#include "Student.hpp"

Student::Student() : Person("неизвестно"), recordBook(0) {
    cout << "создан студент без имени (конструктор по умолчанию)" << endl;
}

Student::Student(const string& studentName, int bookNumber)
    : Person(studentName), recordBook(bookNumber) {
    cout << "создан студент: " << name << " (зачётка №" << bookNumber << ")" << endl;
}

void Student::addGrade(double grade) {
    recordBook.addGrade(grade);
    cout << "  оценка " << grade << " добавлена студенту " << name << endl;
}

double Student::calculateAverage() const {
    return recordBook.calculateAverage();
}

void Student::print() const {
    cout << "студент: " << name << endl;
    cout << "  ";
    recordBook.printGrades();
    cout << "  средний балл: " << calculateAverage() << endl;
}

int Student::getBookNumber() const {
    return recordBook.getBookNumber();
}

const vector<double>& Student::getGrades() const {
    return recordBook.getGrades();
}