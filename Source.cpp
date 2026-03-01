#include <iostream>
using namespace std;
double srednee_arifm(double* spisok, int kolvo){
    double summa = 0;
    for (int i = 0; i < kolvo; i++){
        summa += spisok[i];
    }
    return summa / kolvo;
}
double max_znach(double* spisok, int kolvo){
    double maximum = spisok[0];
    for (int i = 1; i < kolvo; i++)
    {
        if (spisok[i] > maximum)
        {
            maximum = spisok[i];
        }
    }
    return maximum;
}
double min_znach(double* spisok, int kolvo){
    double minimum = spisok[0];
    for (int i = 1; i < kolvo; i++){
        if (spisok[i] < minimum)
        {
            minimum = spisok[i];
        }
    }
    return minimum;
}
int kolvo_bolshe_porog(double* spisok, int kolvo, double porog){
    int c = 0;
    for (int i = 0; i < kolvo; i++){
        if (spisok[i] > porog){
            c++;
        }
    }
    return c;
}
int main(){
    setlocale(LC_ALL, "RUS");
    int kolvo_stud ;
    cout << " введите количество студентов: ";
    cin >> kolvo_stud;
    if (kolvo_stud <= 0)
    {
        cout << "!количество студентов должно быть больше 0!" << endl;
        return 0;
    }
    double* otsenka = new double[kolvo_stud];
    for (int i = 0; i < kolvo_stud; i++)
    {
        do
        {
            cout << "введите средний балл студента " << i + 1 << " (0 - 5): ";
            cin >> otsenka[i];
            if (otsenka[i] < 0 || otsenka[i] > 5)
            {
                cout << "!ошибка! балл должен быть от 0 до 5" << endl;
            }
        } while (otsenka[i] < 0 || otsenka[i] > 5);
    }
    double srednee = srednee_arifm(otsenka, kolvo_stud);
    double max = max_znach(otsenka, kolvo_stud);
    double min = min_znach(otsenka, kolvo_stud);
    double porog;
    cout << "введите порог: ";
    cin >> porog;

    int count = kolvo_bolshe_porog(otsenka, kolvo_stud, porog);
    cout << "\nсредний балл по группе: " << srednee << endl;
    cout << "максимальный балл: " << max << endl;
    cout << "минимальный балл: " << min << endl;
    cout << "количество студентов выше порога: " << count << endl;
    delete[] otsenka;
    return 0;
}