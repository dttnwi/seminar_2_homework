#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// forward declaration
class Student;

vector<double> sredn_otsenki(const vector<Student*>& students);
vector<double> sredn_po_predm(const vector<Student*>& students, const int kolvo_pred);
int best_stud(const vector<double>& srednee);
void sort_students(const vector<double>& srednee);
void filter(vector<pair<int, double>>& student_pairs, double porog);
void count_statistics(const vector<pair<int, double>>& student_pairs);
void printAllPersons(const vector<Person*>& persons);

#endif