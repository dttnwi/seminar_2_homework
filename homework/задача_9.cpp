#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream> 
#include <cstring>
#include <string>
using namespace std;
#pragma pack(push, 1)
struct FileHeader {
    char signature[4];
    int version;
    int studentCount;
};
#pragma pack(pop)
class Person {
protected:
    string name;
public:
    Person(const string& personName) : name(personName) {}

    virtual ~Person() {}

    virtual void print() const {
        cout << "имя: " << name << endl;
    }

    string getName() const {
        return name;
    }
};
class RecordBook {
private:
    int bookNumber;
    vector<double> grades;

public:
    RecordBook(int number) : bookNumber(number) {
        cout << "  создана зачётка №" << bookNumber << endl;
    }

    void addGrade(double grade) {
        if (grade >= 0 && grade <= 5) {
            grades.push_back(grade);
        }
    }

    double calculateAverage() const {
        if (grades.empty()) {
            return 0;
        }
        double summa = 0;
        for (double g : grades) {
            summa += g;
        }
        return summa / grades.size();
    }

    void printGrades() const {
        cout << "зачётка №" << bookNumber << ", оценки: ";
        if (grades.empty()) {
            cout << "нет оценок";
        }
        else {
            for (double g : grades) {
                cout << g << " ";
            }
        }
        cout << endl;
    }

    int getBookNumber() const {
        return bookNumber;
    }

    const vector<double>& getGrades() const {
        return grades;
    }
};
class Student : public Person {
private:
    RecordBook recordBook;

public:
    Student() : Person("неизвестно"), recordBook(0) {
        cout << "создан студент без имени (конструктор по умолчанию)" << endl;
    }

    explicit Student(const string& studentName, int bookNumber)
        : Person(studentName), recordBook(bookNumber) {
        cout << "создан студент: " << name << " (зачётка №" << bookNumber << ")" << endl;
    }

    void addGrade(double grade) {
        recordBook.addGrade(grade);
        cout << "  оценка " << grade << " добавлена студенту " << name << endl;
    }

    double calculateAverage() const {
        return recordBook.calculateAverage();
    }

    void print() const override {
        cout << "студент: " << name << endl;
        cout << "  ";
        recordBook.printGrades();
        cout << "  средний балл: " << calculateAverage() << endl;
    }

    int getBookNumber() const {
        return recordBook.getBookNumber();
    }

    const vector<double>& getGrades() const {
        return recordBook.getGrades();
    }
};

class Teacher : public Person {
private:
    string discipline;

public:
    Teacher(const string& teacherName, const string& teacherDiscipline)
        : Person(teacherName), discipline(teacherDiscipline) {
        cout << "создан преподаватель: " << name << " (предмет: " << discipline << ")" << endl;
    }

    void print() const override {
        cout << "преподаватель: " << name << endl;
        cout << "  предмет: " << discipline << endl;
    }

    string getDiscipline() const {
        return discipline;
    }
};
class Group {
private:
    string groupName;          
    vector<Student*> students; 
public:
    Group(const string& name) : groupName(name) {
        cout << "создана группа: " << groupName << endl;
    }
    void addStudent(Student* student) {
        if (student != nullptr) {
            students.push_back(student);
            cout << "студент " << student->getName() << " добавлен в группу " << groupName << endl;
        }
    }
    void removeStudent(const string& studentName) {
        for (auto it = students.begin(); it != students.end(); ++it) {
            if ((*it)->getName() == studentName) {
                cout << "студент " << studentName << " удалён из группы " << groupName << endl;
                students.erase(it);
                return;
            }
        }
        cout << "студент " << studentName << " не найден в группе " << groupName << endl;
    }
    void removeStudentByIndex(int index) {
        if (index >= 0 && index < students.size()) {
            cout << "студент " << students[index]->getName() << " удалён из группы " << groupName << endl;
            students.erase(students.begin() + index);
        }
        else {
            cout << "ошибка: неверный индекс студента" << endl;
        }
    }
    double calculateGroupAverage() const {
        if (students.empty()) {
            return 0;
        }
        double summa = 0;
        for (Student* s : students) {
            summa += s->calculateAverage();
        }
        return summa / students.size();
    }
    void printGroup() const {
        cout << "\n=== ГРУППА " << groupName << " ===" << endl;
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
    int getSize() const {
        return students.size();
    }
    Student* getStudent(int index) const {
        if (index >= 0 && index < students.size()) {
            return students[index];
        }
        return nullptr;
    }
    string getGroupName() const {
        return groupName;
    }
    ~Group() {
        cout << "группа " << groupName << " удалена" << endl;
    }
};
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

bool saveToFile(const vector<Student*>& students, int kolvo_pred, const string& filename)
{
    ofstream file(filename, ios::binary);
    if (!file)
    {
        cout << "ошибка: не удалось открыть файл для записи!" << endl;
        return false;
    }

    FileHeader header;
    strcpy(header.signature, "GRAD");
    header.version = 1;
    header.studentCount = students.size();

    cout << "\n=== СОХРАНЕНИЕ В ФАЙЛ ===" << endl;
    cout << "размер структуры FileHeader: " << sizeof(FileHeader) << " байт" << endl;

    file.write(reinterpret_cast<char*>(&header), sizeof(FileHeader));
    file.write(reinterpret_cast<const char*>(&kolvo_pred), sizeof(int));

    for (int i = 0; i < students.size(); i++)
    {
        string name = students[i]->getName();
        int nameLength = name.length();
        file.write(reinterpret_cast<const char*>(&nameLength), sizeof(int));
        file.write(name.c_str(), nameLength);

        int bookNumber = students[i]->getBookNumber();
        file.write(reinterpret_cast<const char*>(&bookNumber), sizeof(int));

        const vector<double>& grades = students[i]->getGrades();
        for (int j = 0; j < kolvo_pred; j++)
        {
            file.write(reinterpret_cast<const char*>(&grades[j]), sizeof(double));
        }
    }

    file.close();
    cout << "данные успешно сохранены в файл: " << filename << endl;
    return true;
}

bool loadFromFile(vector<Student*>& students, int& kolvo_pred, const string& filename)
{
    ifstream file(filename, ios::binary);
    if (!file)
    {
        cout << "ошибка: не удалось открыть файл для чтения!" << endl;
        return false;
    }

    FileHeader header;
    file.read(reinterpret_cast<char*>(&header), sizeof(FileHeader));

    cout << "\n=== ЧТЕНИЕ ИЗ ФАЙЛА ===" << endl;

    if (strcmp(header.signature, "GRAD") != 0)
    {
        cout << "ошибка: неверная сигнатура файла!" << endl;
        file.close();
        return false;
    }

    cout << "сигнатура: " << header.signature << endl;
    cout << "версия: " << header.version << endl;
    cout << "количество студентов: " << header.studentCount << endl;

    file.read(reinterpret_cast<char*>(&kolvo_pred), sizeof(int));
    cout << "количество предметов: " << kolvo_pred << endl;

    for (Student* s : students) {
        delete s;
    }
    students.clear();

    for (int i = 0; i < header.studentCount; i++)
    {
        int nameLength;
        file.read(reinterpret_cast<char*>(&nameLength), sizeof(int));

        char* nameBuffer = new char[nameLength + 1];
        file.read(nameBuffer, nameLength);
        nameBuffer[nameLength] = '\0';
        string name(nameBuffer);
        delete[] nameBuffer;

        int bookNumber;
        file.read(reinterpret_cast<char*>(&bookNumber), sizeof(int));

        Student* student = new Student(name, bookNumber);

        for (int j = 0; j < kolvo_pred; j++)
        {
            double grade;
            file.read(reinterpret_cast<char*>(&grade), sizeof(double));
            student->addGrade(grade);
        }

        students.push_back(student);
    }

    file.close();
    cout << "данные успешно загружены из файла: " << filename << endl;
    return true;
}

void printAllPersons(const vector<Person*>& persons)
{
    cout << "\n=== ВСЕ ЛЮДИ (ПОЛИМОРФИЗМ) ===" << endl;
    for (const auto& person : persons) {
        person->print();
        cout << "----------------" << endl;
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
        saveToFile(students, kolvo_pred, filename);
    }
    else if (vybor == 2)
    {
        string filename;
        cout << "введите имя файла для загрузки: ";
        cin >> filename;

        if (!loadFromFile(students, kolvo_pred, filename))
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