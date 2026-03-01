#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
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
    int kolvo_otl = 0;
    double porog = 4.5;
    for_each(student_pairs.begin(), student_pairs.end(),
        [&excellent_count, porog](const pair<int, double>& p) {
            if (p.second >= porog) {
                kolvo_otl++;
            }
        });
    cout << "\nколичество отличников (средний балл >= " << porog << "): "
        << kolvo_otl << endl;
}

int main()
{
    setlocale(LC_ALL, "RUS");
    int kolvo_stud, kolvo_pred;
    cout << "введите количество студентов: ";
    cin >> kolvo_stud;
    cout << "введите количество предметов: ";
    cin >> kolvo_pred;

    if (kolvo_stud <= 0 || kolvo_pred <= 0)
    {
        cout << "ошибка: значения должны быть больше 0\n";
        return 0;
    }
    vector<vector<double>> otsenki(kolvo_stud, vector<double>(kolvo_pred));
    tablitsa_otsenok(otsenki, kolvo_stud, kolvo_pred);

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

    return 0;
}