#include "Group.hpp"
#include "Student.hpp"  // здесь уже нужно полное определение

Group::Group(const string& name) : groupName(name) {
    cout << "создана группа: " << groupName << endl;
}

Group::~Group() {
    cout << "группа " << groupName << " удалена" << endl;
}

void Group::addStudent(Student* student) {
    if (student != nullptr) {
        students.push_back(student);
        cout << "студент " << student->getName() << " добавлен в группу " << groupName << endl;
    }
}

void Group::removeStudent(const string& studentName) {
    for (auto it = students.begin(); it != students.end(); ++it) {
        if ((*it)->getName() == studentName) {
            cout << "студент " << studentName << " удалЄн из группы " << groupName << endl;
            students.erase(it);
            return;
        }
    }
    cout << "студент " << studentName << " не найден в группе " << groupName << endl;
}

void Group::removeStudentByIndex(int index) {
    if (index >= 0 && index < students.size()) {
        cout << "студент " << students[index]->getName() << " удалЄн из группы " << groupName << endl;
        students.erase(students.begin() + index);
    }
    else {
        cout << "ошибка: неверный индекс студента" << endl;
    }
}

double Group::calculateGroupAverage() const {
    if (students.empty()) {
        return 0;
    }
    double summa = 0;
    for (Student* s : students) {
        summa += s->calculateAverage();
    }
    return summa / students.size();
}

void Group::printGroup() const {
    cout << "\n=== √–”ѕѕј " << groupName << " ===" << endl;
    if (students.empty()) {
        cout << "в группе нет студентов" << endl;
        return;
    }
    cout << "количество студентов: " << students.size() << endl;
    cout << "средний балл группы: " << calculateGroupAverage() << endl;
    cout << "список студентов:" << endl;
    for (int i = 0; i < students.size(); i++) {
        cout << i + 1 << ". ";
        students[i]->print();
    }
}

int Group::getSize() const {
    return students.size();
}

Student* Group::getStudent(int index) const {
    if (index >= 0 && index < students.size()) {
        return students[index];
    }
    return nullptr;
}

string Group::getGroupName() const {
    return groupName;
}