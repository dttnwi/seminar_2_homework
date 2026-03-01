#include "Person.hpp"

Person::Person(const string& personName) : name(personName) {}

Person::~Person() {}

void Person::print() const {
    cout << "имя: " << name << endl;
}

string Person::getName() const {
    return name;
}