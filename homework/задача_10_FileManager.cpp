#include "FileManager.hpp"
#include "Student.hpp"

bool FileManager::saveToFile(const vector<Student*>& students, int kolvo_pred, const string& filename) {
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

bool FileManager::loadFromFile(vector<Student*>& students, int& kolvo_pred, const string& filename) {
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