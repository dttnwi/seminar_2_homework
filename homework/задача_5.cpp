#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream> 
#include <cstring>
using namespace std;
#pragma pack(push, 1)
struct FileHeader {
    char signature[4];     
    int version;         
    int studentCount; 
};
#pragma pack(pop)
void tablitsa_otsenok(vector<vector<double>>& otsenki, const int kolvo_stud, const int kolvo_pred)
{
    for (int i = 0; i < kolvo_stud; i++)
    {
        cout << "\nстудент " << i + 1 << endl;
        for (int j = 0; j < kolvo_pred; j++)
        {
            do
            {
                cout << "  предмет " << j + 1 << " (0-5): ";
                cin >> otsenki[i][j];

                if (otsenki[i][j] < 0 || otsenki[i][j] > 5)
                    cout << "  !ошибка! введите число от 0 до 5\n";
            } while (otsenki[i][j] < 0 || otsenki[i][j] > 5);
        }
    }
}
vector<double> sredn_otsenki(vector<vector<double>>& otsenki, const int kolvo_stud, const int kolvo_pred)
{
    vector<double> srednee(kolvo_stud);
    for (int i = 0; i < kolvo_stud; i++)
    {
        double summa = 0;
        for (int j = 0; j < kolvo_pred; j++)
            summa += otsenki[i][j];
        srednee[i] = summa / kolvo_pred;
    }
    return srednee;
}

vector<double> sredn_po_predm(vector<vector<double>>& otsenki, const int kolvo_stud, const int kolvo_pred)
{
    vector<double> srednee(kolvo_pred);
    for (int j = 0; j < kolvo_pred; j++)
    {
        double summa = 0;
        for (int i = 0; i < kolvo_stud; i++)
            summa += otsenki[i][j];

        srednee[j] = summa / kolvo_stud;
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
    int sort_call_count = 0;

    sort(student_pairs.begin(), student_pairs.end(),
        [sort_call_count](const pair<int, double>& a, const pair<int, double>& b) mutable {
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
        auto print_row = [&place](int index, double avg) {
            cout << "   " << place << "   |    " << index + 1 << "    |     " << avg << endl;
            };
        print_row(p.first, p.second);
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
bool saveToFile(const vector<vector<double>>& otsenki, int kolvo_stud, int kolvo_pred, const string& filename)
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
    header.studentCount = kolvo_stud;   
    cout << "\n=== СОХРАНЕНИЕ В ФАЙЛ ===" << endl;
    cout << "размер структуры FileHeader: " << sizeof(FileHeader) << " байт" << endl;
    file.write(reinterpret_cast<char*>(&header), sizeof(FileHeader));
    file.write(reinterpret_cast<const char*>(&kolvo_pred), sizeof(int));
    for (int i = 0; i < kolvo_stud; i++)
    {
        for (int j = 0; j < kolvo_pred; j++)
        {
            file.write(reinterpret_cast<const char*>(&otsenki[i][j]), sizeof(double));
        }
    }

    file.close();
    cout << "данные успешно сохранены в файл: " << filename << endl;
    return true;
}
bool loadFromFile(vector<vector<double>>& otsenki, int& kolvo_stud, int& kolvo_pred, const string& filename)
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
    kolvo_stud = header.studentCount;
    otsenki.resize(kolvo_stud, vector<double>(kolvo_pred));
    for (int i = 0; i < kolvo_stud; i++)
    {
        for (int j = 0; j < kolvo_pred; j++)
        {
            file.read(reinterpret_cast<char*>(&otsenki[i][j]), sizeof(double));
        }
    }

    file.close();
    cout << "данные успешно загружены из файла: " << filename << endl;
    return true;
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

    vector<vector<double>> otsenki;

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

        otsenki.resize(kolvo_stud, vector<double>(kolvo_pred));
        tablitsa_otsenok(otsenki, kolvo_stud, kolvo_pred);
        string filename;
        cout << "\nвведите имя файла для сохранения: ";
        cin >> filename;
        saveToFile(otsenki, kolvo_stud, kolvo_pred, filename);
    }
    else if (vybor == 2)
    {
        string filename;
        cout << "введите имя файла для загрузки: ";
        cin >> filename;

        if (!loadFromFile(otsenki, kolvo_stud, kolvo_pred, filename))
        {
            return 0;
        }
    }
    else
    {
        cout << "неверный выбор!" << endl;
        return 0;
    }
    vector<double> sr_ot = sredn_otsenki(otsenki, kolvo_stud, kolvo_pred);
    vector<double> sr_p_p = sredn_po_predm(otsenki, kolvo_stud, kolvo_pred);

    cout << "\nсредний балл каждого студента:\n";
    for (int i = 0; i < kolvo_stud; i++)
        cout << "студент " << i + 1 << ": " << sr_ot[i] << endl;

    cout << "\nсредний балл по каждому предмету:\n";
    for (int j = 0; j < kolvo_pred; j++)
        cout << "предмет " << j + 1 << ": " << sr_p_p[j] << endl;

    int best = best_stud(sr_ot);
    cout << "\nлучший студент👑: " << best + 1
        << " (средний балл = " << sr_ot[best] << ")\n";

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
            cout << "студент " << p.first + 1 << ": средний балл = " << p.second << endl;
        }
    }
    else
    {
        cout << "\nне осталось студентов после фильтрации!" << endl;
    }

    return 0;
}