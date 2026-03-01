#include <iostream>
#include <vector>
#include <string>
#include "Person.hpp"
#include "Student.hpp"
#include "Teacher.hpp"
#include "Group.hpp"
#include "FileManager.hpp"
#include "Utils.hpp"
using namespace std;

void tablitsa_otsenok(vector<Student*>& students, const int kolvo_pred)
{
    for (int i = 0; i < students.size(); i++)
    {
        cout << "\n" << students[i]->getName() << " (зачётка №" << students[i]->getBookNumber() << ")" << endl;
        for (int j = 0; j < kolvo_pred; j++)
        {
            double grade;
            do
            {
                cout << "  предмет " << j + 1 << " (0-5): ";
                cin >> grade;

                if (grade < 0 || grade > 5)
                    cout << "  !ошибка! введите число от 0 до 5\n";
            } while (grade < 0 || grade > 5);

            students[i]->addGrade(grade);
        }
    }
}

int main()
{
    setlocale(LC_ALL, "RUS");

    int kolvo_stud, kolvo_pred;
    int vybor;

    cout << "выберите действие:" << endl;
    cout << "1 - ввести новые данные" << endl;
    cout << "2 - загрузить данные из файла" << endl;
    cout << "ваш выбор: ";
    cin >> vybor;

    vector<Student*> students;
    vector<Person*> allPersons;

    if (vybor == 1)
    {
        cout << "введите количество студентов: ";
        cin >> kolvo_stud;
        cout << "введите количество предметов: ";
        cin >> kolvo_pred;

        if (kolvo_stud <= 0 || kolvo_pred <= 0)
        {
            cout << "ошибка: значения должны быть больше 0\n";
            return 0;
        }

        for (int i = 0; i < kolvo_stud; i++)
        {
            string name;
            int bookNumber;
            cout << "\nвведите имя студента " << i + 1 << ": ";
            cin.ignore();
            getline(cin, name);
            cout << "введите номер зачётной книжки: ";
            cin >> bookNumber;

            Student* student = new Student(name, bookNumber);
            students.push_back(student);
            allPersons.push_back(student);
        }

        tablitsa_otsenok(students, kolvo_pred);

        string filename;
        cout << "\nвведите имя файла для сохранения: ";
        cin >> filename;
        FileManager::saveToFile(students, kolvo_pred, filename);
    }
    else if (vybor == 2)
    {
        string filename;
        cout << "введите имя файла для загрузки: ";
        cin >> filename;

        if (!FileManager::loadFromFile(students, kolvo_pred, filename))
        {
            return 0;
        }
        kolvo_stud = students.size();

        for (Student* s : students) {
            allPersons.push_back(s);
        }
    }
    else
    {
        cout << "неверный выбор!" << endl;
        return 0;
    }

    string teacherName, teacherDiscipline;
    cout << "\nвведите имя преподавателя: ";
    cin.ignore();
    getline(cin, teacherName);
    cout << "введите предмет преподавателя: ";
    getline(cin, teacherDiscipline);

    Teacher* teacher = new Teacher(teacherName, teacherDiscipline);
    allPersons.push_back(teacher);

    cout << "\n=== ДЕМОНСТРАЦИЯ РАБОТЫ ГРУППЫ ===" << endl;
    string groupName;
    cout << "введите название группы: ";
    getline(cin, groupName);
    Group group(groupName);

    for (Student* s : students) {
        group.addStudent(s);
    }
    group.printGroup();

    if (group.getSize() > 0) {
        cout << "\n--- демонстрация удаления студента ---" << endl;
        cout << "введите имя студента для удаления: ";
        string nameToRemove;
        getline(cin, nameToRemove);
        group.removeStudent(nameToRemove);
        group.printGroup();
    }

    cout << "\nсредний балл группы " << group.getGroupName() << ": "
        << group.calculateGroupAverage() << endl;

    vector<double> sr_ot = sredn_otsenki(students);
    vector<double> sr_p_p = sredn_po_predm(students, kolvo_pred);

    cout << "\nсредний балл каждого студента:\n";
    for (int i = 0; i < kolvo_stud; i++)
        cout << "студент " << i + 1 << " (" << students[i]->getName()
        << ", зачётка №" << students[i]->getBookNumber() << "): " << sr_ot[i] << endl;

    cout << "\nсредний балл по каждому предмету:\n";
    for (int j = 0; j < kolvo_pred; j++)
        cout << "предмет " << j + 1 << ": " << sr_p_p[j] << endl;

    int best = best_stud(sr_ot);
    cout << "\nлучший студент👑: " << students[best]->getName()
        << " (зачётка №" << students[best]->getBookNumber()
        << ", средний балл = " << sr_ot[best] << ")\n";

    sort_students(sr_ot);

    vector<pair<int, double>> student_pairs;
    for (int i = 0; i < sr_ot.size(); i++)
    {
        student_pairs.push_back(make_pair(i, sr_ot[i]));
    }

    cout << "\n--- СТАТИСТИКА ДО ФИЛЬТРАЦИИ ---";
    count_statistics(student_pairs);

    double porog_filtra = 3.0;
    filter(student_pairs, porog_filtra);

    cout << "\n--- СТАТИСТИКА ПОСЛЕ ФИЛЬТРАЦИИ ---";
    count_statistics(student_pairs);

    if (!student_pairs.empty())
    {
        cout << "\nоставшиеся студенты:" << endl;
        for (const auto& p : student_pairs)
        {
            cout << "студент " << students[p.first]->getName()
                << " (зачётка №" << students[p.first]->getBookNumber()
                << "): средний балл = " << p.second << endl;
        }
    }
    else
    {
        cout << "\nне осталось студентов после фильтрации!" << endl;
    }

    printAllPersons(allPersons);

    for (Person* p : allPersons) {
        delete p;
    }

    return 0;
}