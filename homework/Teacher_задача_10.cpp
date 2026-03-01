#include "Teacher.hpp"

Teacher::Teacher(const string& teacherName, const string& teacherDiscipline)
    : Person(teacherName), discipline(teacherDiscipline) {
    cout << "создан преподаватель: " << name << " (предмет: " << discipline << ")" << endl;
}

void Teacher::print() const {
    cout << "преподаватель: " << name << endl;
    cout << "  предмет: " << discipline << endl;
}

string Teacher::getDiscipline() const {
    return discipline;
}