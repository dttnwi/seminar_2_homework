#include "Utils.hpp"
#include "Student.hpp"
#include "Teacher.hpp"
#include "Person.hpp"

vector<double> sredn_otsenki(const vector<Student*>& students)
{
    vector<double> srednee(students.size());
    for (int i = 0; i < students.size(); i++)
    {
        srednee[i] = students[i]->calculateAverage();
    }
    return srednee;
}
vector<double> sredn_po_predm(const vector<Student*>& students, const int kolvo_pred)
{
    vector<double> srednee(kolvo_pred, 0);
    for (int j = 0; j < kolvo_pred; j++)
    {
        double summa = 0;
        for (int i = 0; i < students.size(); i++)
        {
            const vector<double>& grades = students[i]->getGrades();
            if (j < grades.size()) {
                summa += grades[j];
            }
        }
        srednee[j] = summa / students.size();
    }
    return srednee;
}

int best_stud(const vector<double>& srednee)
{
    int index = 0;
    for (int i = 1; i < srednee.size(); i++)
    {
        if (srednee[i] > srednee[index])
            index = i;
    }
    return index;
}

void sort_students(const vector<double>& srednee)
{
    vector<pair<int, double>> student_pairs;
    for (int i = 0; i < srednee.size(); i++)
    {
        student_pairs.push_back(make_pair(i, srednee[i]));
    }

    sort(student_pairs.begin(), student_pairs.end(),
        [](const pair<int, double>& a, const pair<int, double>& b) {
            if (a.second != b.second) {
                return a.second > b.second;
            }
            return a.first < b.first;
        });

    cout << "\n=== ОТСОРТИРОВАННЫЙ СПИСОК СТУДЕНТОВ ===" << endl;
    cout << "место | студент | средний балл" << endl;
    cout << "------------------------------" << endl;

    int place = 1;
    for (const auto& p : student_pairs) {
        cout << "   " << place << "   |    " << p.first + 1 << "    |     " << p.second << endl;
        place++;
    }
}

void filter(vector<pair<int, double>>& student_pairs, double porog)
{
    cout << "\n=== ФИЛЬТРАЦИЯ СТУДЕНТОВ ===" << endl;
    cout << "исходное количество студентов: " << student_pairs.size() << endl;
    cout << "порог отсечения: " << porog << endl;

    auto new_end = remove_if(student_pairs.begin(), student_pairs.end(),
        [porog](const pair<int, double>& p) {
            return p.second < porog;
        });
    student_pairs.erase(new_end, student_pairs.end());

    cout << "осталось студентов после фильтрации: " << student_pairs.size() << endl;
}

void count_statistics(const vector<pair<int, double>>& student_pairs)
{
    cout << "\n=== СТАТИСТИКА ===" << endl;

    int otlichniki = 0;
    int risk_otschisleniya = 0;

    for_each(student_pairs.begin(), student_pairs.end(),
        [&otlichniki, &risk_otschisleniya](const pair<int, double>& p) {
            if (p.second >= 4.5) {
                otlichniki++;
            }
            if (p.second < 3.0) {
                risk_otschisleniya++;
            }
        });

    cout << "количество отличников (средний балл ≥ 4.5): " << otlichniki << endl;
    cout << "количество студентов, близких к отчислению (средний балл < 3.0): " << risk_otschisleniya << endl;
}

void printAllPersons(const vector<Person*>& persons)
{
    cout << "\n=== ВСЕ ЛЮДИ ===" << endl;
    for (const auto& person : persons) {
        person->print();
        cout << "----------------" << endl;
    }
}