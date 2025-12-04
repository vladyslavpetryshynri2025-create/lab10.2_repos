#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h> 

using namespace std;

enum Specialty { KN, IT, ME, FI, TN };
string specialtyStr[] = { "Комп.Науки", "Інформатика", "Мат.Екон", "Фізика", "Трудове" };

struct Student
{
    string prizv;
    unsigned kurs;
    Specialty specialty;
    int physics;
    int math;
    int inform;
};

void Create(Student* p, const int N);
void Print(Student* p, const int N);
void Sort(Student* p, const int N); 
void PrintIndexSorted(Student* p, const int N); 
int BinSearch(Student* p, const int N, const string prizv, const unsigned kurs, const Specialty specialty);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть кількість студентів N: "; cin >> N;

    Student* p = new Student[N];
    int menuItem;

    string searchPrizv;
    int searchKurs;
    int searchSpec;
    int foundIndex;

    do {
        cout << endl << endl;
        cout << "Виберіть дію:" << endl;
        cout << " [1] - введення даних з клавіатури" << endl;
        cout << " [2] - вивід даних на екран" << endl;
        cout << " [3] - ФІЗИЧНЕ впорядкування (Task 1)" << endl;
        cout << " [4] - ІНДЕКСНЕ впорядкування та вивід (Task 2)" << endl;
        cout << " [5] - БІНАРНИЙ пошук (Task 3)" << endl;
        cout << " [0] - вихід" << endl << endl;
        cout << "Введіть значення: "; cin >> menuItem;
        cout << endl;

        switch (menuItem)
        {
        case 1:
            Create(p, N);
            break;
        case 2:
            Print(p, N);
            break;
        case 3:
            Sort(p, N);
            cout << "Масив фізично впорядковано." << endl;
            break;
        case 4:
            PrintIndexSorted(p, N);
            break;
        case 5:
            cout << "Введіть ключі для пошуку:" << endl;
            cout << " Курс: "; cin >> searchKurs;
            cin.get(); 
            cout << " Прізвище: "; getline(cin, searchPrizv);
            cout << " Спеціальність (0 - КН, 1 - ІТ, 2 - МЕ, 3 - ФІ, 4 - ТН): "; cin >> searchSpec;

            foundIndex = BinSearch(p, N, searchPrizv, searchKurs, (Specialty)searchSpec);

            if (foundIndex != -1)
                cout << "Студента знайдено в позиції: " << foundIndex + 1 << endl;
            else
                cout << "Студента не знайдено (перевірте, чи масив відсортований фізично!)." << endl;
            break;
        case 0:
            break;
        default:
            cout << "Ви ввели помилкове значення!" << endl;
        }
    } while (menuItem != 0);

    delete[] p; 
    return 0;
}

void Create(Student* p, const int N)
{
    int spec;
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;
        cin.get(); 
        cin.sync();

        cout << " прізвище: "; getline(cin, p[i].prizv);
        cout << " курс: "; cin >> p[i].kurs;
        cout << " спеціальність (0 - КН, 1 - ІТ, 2 - МЕ, 3 - ФІ, 4 - ТН): "; cin >> spec;
        p[i].specialty = (Specialty)spec;

        cout << " оцінка з фізики: "; cin >> p[i].physics;
        cout << " оцінка з математики: "; cin >> p[i].math;
        cout << " оцінка з інформатики: "; cin >> p[i].inform;

        cout << endl;
    }
}

void Print(Student* p, const int N)
{
    cout << "==================================================================================" << endl;
    cout << "| № | Прізвище | Курс | Спеціальність | Фізика | Матем. | Інформ. |" << endl;
    cout << "----------------------------------------------------------------------------------" << endl;
    for (int i = 0; i < N; i++)
    {
        cout << "| " << setw(2) << right << i + 1 << " ";
        cout << "| " << setw(13) << left << p[i].prizv;
        cout << "| " << setw(4) << right << p[i].kurs << " ";
        cout << "| " << setw(14) << left << specialtyStr[p[i].specialty];
        cout << "| " << setw(6) << right << p[i].physics << " ";
        cout << "| " << setw(6) << right << p[i].math << " ";
        cout << "| " << setw(7) << right << p[i].inform << " |" << endl;
    }
    cout << "==================================================================================" << endl;
}

void Sort(Student* p, const int N)
{
    Student tmp;
    for (int i0 = 0; i0 < N - 1; i0++) 
        for (int i1 = 0; i1 < N - i0 - 1; i1++)
        {
            if ((p[i1].kurs > p[i1 + 1].kurs)
                ||
                (p[i1].kurs == p[i1 + 1].kurs && p[i1].prizv > p[i1 + 1].prizv)
                ||
                (p[i1].kurs == p[i1 + 1].kurs && p[i1].prizv == p[i1 + 1].prizv && p[i1].specialty > p[i1 + 1].specialty))
            {
                tmp = p[i1];
                p[i1] = p[i1 + 1];
                p[i1 + 1] = tmp;
            }
        }
}

void PrintIndexSorted(Student* p, const int N)
{
    int* I = new int[N];
    for (int i = 0; i < N; i++)
        I[i] = i; 

    int tmp;
    for (int i0 = 0; i0 < N - 1; i0++)
        for (int i1 = 0; i1 < N - i0 - 1; i1++)
        {
            if ((p[I[i1]].kurs > p[I[i1 + 1]].kurs)
                ||
                (p[I[i1]].kurs == p[I[i1 + 1]].kurs && p[I[i1]].prizv > p[I[i1 + 1]].prizv)
                ||
                (p[I[i1]].kurs == p[I[i1 + 1]].kurs && p[I[i1]].prizv == p[I[i1 + 1]].prizv && p[I[i1]].specialty > p[I[i1 + 1]].specialty))
            {
                tmp = I[i1];
                I[i1] = I[i1 + 1];
                I[i1 + 1] = tmp;
            }
        }

    cout << "Дані виведені за допомогою ІНДЕКСНОГО масиву:" << endl;
    cout << "==================================================================================" << endl;
    cout << "| № | Прізвище | Курс | Спеціальність | Фізика | Матем. | Інформ. |" << endl;
    cout << "----------------------------------------------------------------------------------" << endl;
    for (int i = 0; i < N; i++)
    {
        cout << "| " << setw(2) << right << i + 1 << " ";
        cout << "| " << setw(13) << left << p[I[i]].prizv;
        cout << "| " << setw(4) << right << p[I[i]].kurs << " ";
        cout << "| " << setw(14) << left << specialtyStr[p[I[i]].specialty];
        cout << "| " << setw(6) << right << p[I[i]].physics << " ";
        cout << "| " << setw(6) << right << p[I[i]].math << " ";
        cout << "| " << setw(7) << right << p[I[i]].inform << " |" << endl;
    }
    cout << "==================================================================================" << endl;

    delete[] I; 
}

int BinSearch(Student* p, const int N, const string prizv, const unsigned kurs, const Specialty specialty)
{
    int L = 0, R = N - 1, m;
    do {
        m = (L + R) / 2;
        if (p[m].kurs == kurs && p[m].prizv == prizv && p[m].specialty == specialty)
            return m;

        if ((p[m].kurs < kurs)
            ||
            (p[m].kurs == kurs && p[m].prizv < prizv)
            ||
            (p[m].kurs == kurs && p[m].prizv == prizv && p[m].specialty < specialty))
        {
            L = m + 1;
        }
        else
        {
            R = m - 1;
        }
    } while (L <= R);

    return -1;
}