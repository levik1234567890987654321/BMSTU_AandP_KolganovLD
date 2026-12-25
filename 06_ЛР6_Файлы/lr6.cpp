// Лабораторная работа №6. Файлы. Вариант 11.
// Программа объединяет три части:
//   1 - ЛР1: расчёт по двум формулам (lr1_in.txt -> lr1_out.txt);
//   2 - ЛР4: обработка одномерного массива (lr4_in.txt -> lr4_out.txt);
//   3 - ЛР5: приведение матрицы к треугольному виду (lr5_in.txt -> lr5_out.txt).
// Если входные файлы отсутствуют, программа создаёт их с тестовыми данными.
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

const double PI = 3.14159265358979323846;

// ==================== Часть 1. Лабораторная работа №1 ====================

// Первая формула варианта 11
double f1(double alpha)
{
    double sinA = sin(alpha);
    double sin2A = sin(2.0 * alpha);
    return (1.0 - 2.0 * sinA * sinA) / (1.0 + sin2A);
}

// Вторая формула варианта 11
double f2(double alpha)
{
    double tgA = tan(alpha);
    return (1.0 - tgA) / (1.0 + tgA);
}

// Часть 1: ввод значений alpha из файла lr1_in.txt, вывод таблицы в lr1_out.txt.
// Формат входного файла: две строки-комментария (начинаются с #),
// далее в каждой строке одно значение alpha (в градусах).
int runPart1()
{
    ifstream fin("lr1_in.txt");
    if (!fin.is_open()) {
        cout << "Не удалось открыть файл lr1_in.txt" << endl;
        return 1;
    }

    ofstream fout("lr1_out.txt");
    if (!fout.is_open()) {
        cout << "Не удалось открыть файл lr1_out.txt" << endl;
        fin.close();
        return 2;
    }

    fout << "+========+============+============+============+\n";
    fout << "I ALPHA  I     Z1     I     Z2     I  |Z1-Z2|   I\n";
    fout << "+========+============+============+============+\n";

    string line;
    // Пропускаем две строки заголовка файла
    getline(fin, line);
    getline(fin, line);

    double alphaDeg = 0.0;
    while (fin >> alphaDeg) {
        double alpha = alphaDeg * PI / 180.0;
        double sin2A = sin(2.0 * alpha);
        double tgA = tan(alpha);

        fout << "I " << setw(6) << fixed << setprecision(2) << alphaDeg << " I";

        // Проверка области допустимых значений
        bool ok = fabs(1.0 + sin2A) > 1e-12 &&
                  fabs(cos(alpha)) > 1e-12 &&
                  fabs(1.0 + tgA) > 1e-12;

        if (!ok) {
            fout << "   не опр.  I   не опр.  I     -      I\n";
        }
        else {
            double z1 = f1(alpha);
            double z2 = f2(alpha);
            if (fabs(z1) < 1e-9) z1 = 0.0;
            if (fabs(z2) < 1e-9) z2 = 0.0;
            fout << setw(12) << setprecision(6) << z1 << " I"
                 << setw(12) << z2 << " I"
                 << setw(12) << fabs(z1 - z2) << " I\n";
        }
        fout << "+--------+------------+------------+------------+\n";
    }

    fin.close();
    fout.close();

    cout << "Результаты записаны в файл lr1_out.txt" << endl;
    return 0;
}

// ==================== Часть 2. Лабораторная работа №4 ====================

// 1. Номер минимального по модулю элемента (нумерация с 1)
int MinAbsIndex(const vector<double> &mass, double &value)
{
    int index = 0;
    for (int i = 1; i < (int)mass.size(); ++i) {
        if (fabs(mass[i]) < fabs(mass[index])) {
            index = i;
        }
    }
    value = mass[index];
    return index + 1;
}

// 2. Сумма модулей элементов после первого отрицательного элемента
double SumAbsAfterNegative(const vector<double> &mass, int &pos)
{
    pos = -1;
    for (int i = 0; i < (int)mass.size(); ++i) {
        if (mass[i] < 0.0) {
            pos = i;
            break;
        }
    }
    if (pos == -1) {
        return 0.0;
    }
    double sum = 0.0;
    for (int i = pos + 1; i < (int)mass.size(); ++i) {
        sum += fabs(mass[i]);
    }
    return sum;
}

// 3. Сжатие массива: удаление элементов из интервала [a, b]
vector<double> Compress(const vector<double> &mass, double a, double b)
{
    vector<double> result(mass.size(), 0.0);
    int j = 0;
    for (int i = 0; i < (int)mass.size(); ++i) {
        if (!(mass[i] >= a && mass[i] <= b)) {
            result[j] = mass[i];
            ++j;
        }
    }
    return result;
}

// Часть 2: исходные данные (N, a, b) читаются из файла lr4_in.txt,
// результаты записываются в файл lr4_out.txt.
// Формат входного файла:
// # N a b
// 10  -1.5  2.0
int runPart2()
{
    ifstream fin("lr4_in.txt");
    if (!fin.is_open()) {
        cout << "Не удалось открыть файл lr4_in.txt" << endl;
        return 1;
    }

    string header;
    getline(fin, header);

    int N = 0;
    double a = 0.0, b = 0.0;
    if (!(fin >> N >> a >> b)) {
        cout << "Неверный формат входного файла" << endl;
        fin.close();
        return 2;
    }
    fin.close();

    if (N > 30) N = 30;
    else if (N < 5) N = 5;
    if (a > b) {
        double t = a;
        a = b;
        b = t;
    }

    // Формирование массива генератором случайных чисел
    vector<double> mass(N);
    for (int i = 0; i < N; ++i) {
        mass[i] = -5.0 + (double)rand() / RAND_MAX * 10.0;
    }

    double minValue = 0.0;
    int minNumber = MinAbsIndex(mass, minValue);
    int negPos = -1;
    double sumAbs = SumAbsAfterNegative(mass, negPos);
    vector<double> compressed = Compress(mass, a, b);

    ofstream fout("lr4_out.txt");
    if (!fout.is_open()) {
        cout << "Не удалось открыть файл lr4_out.txt" << endl;
        return 3;
    }

    fout << "# Лабораторная работа №6, часть 2 (ЛР4, вариант 11)" << endl;
    fout << "# Исходные данные: N = " << N
         << ", a = " << a << ", b = " << b << endl << endl;

    fout << fixed << setprecision(3);
    fout << "Начальное состояние массива:" << endl;
    for (int i = 0; i < N; ++i) {
        fout << setw(9) << mass[i];
    }
    fout << endl << endl;

    fout << "1. Номер минимального по модулю элемента: " << minNumber
         << " (значение " << minValue << ")" << endl;

    if (negPos == -1) {
        fout << "2. Отрицательных элементов нет, сумма равна 0.000" << endl;
    }
    else {
        fout << "2. Первый отрицательный элемент: mass[" << negPos + 1
             << "] = " << mass[negPos] << endl;
        fout << "   Сумма модулей элементов после него: " << sumAbs << endl;
    }

    fout << endl << "Конечное состояние массива (удалены элементы из ["
         << a << "; " << b << "]):" << endl;
    for (int i = 0; i < N; ++i) {
        fout << setw(9) << compressed[i];
    }
    fout << endl;

    fout.close();

    cout << "Результаты записаны в файл lr4_out.txt" << endl;
    return 0;
}

// ==================== Часть 3. Лабораторная работа №5 ====================

typedef vector<vector<double> > Matrix;

// Вывод матрицы в поток
void PrintMatr(ostream &os, const Matrix &matr)
{
    int nRow = (int)matr.size();
    int nCol = nRow > 0 ? (int)matr[0].size() : 0;
    for (int i = 0; i < nRow; ++i) {
        for (int j = 0; j < nCol; ++j) {
            os << setw(10) << fixed << setprecision(3) << matr[i][j];
        }
        os << endl;
    }
}

// Приведение системы к треугольному виду (прямой ход метода Гаусса)
void ToTriangle(Matrix &matr)
{
    int n = (int)matr.size();
    for (int k = 0; k < n; ++k) {
        int pivot = k;
        for (int i = k + 1; i < n; ++i) {
            if (fabs(matr[i][k]) > fabs(matr[pivot][k])) {
                pivot = i;
            }
        }
        if (fabs(matr[pivot][k]) < 1e-12) {
            continue;
        }
        if (pivot != k) {
            swap(matr[k], matr[pivot]);
        }
        for (int i = k + 1; i < n; ++i) {
            double coef = matr[i][k] / matr[k][k];
            for (int j = k; j <= n; ++j) {
                matr[i][j] -= coef * matr[k][j];
                if (fabs(matr[i][j]) < 1e-12) matr[i][j] = 0.0;
            }
        }
    }
}

// Количество строк, среднее арифметическое которых меньше c
int CountRowsLessMean(const Matrix &matr, double c)
{
    int nRow = (int)matr.size();
    if (nRow == 0) {
        return 0;
    }
    int nCol = (int)matr[0].size() - 1;   // без столбца свободных членов
    int count = 0;
    for (int i = 0; i < nRow; ++i) {
        double sum = 0.0;
        for (int j = 0; j < nCol; ++j) {
            sum += matr[i][j];
        }
        if (sum / nCol < c) {
            ++count;
        }
    }
    return count;
}

// Часть 3: матрица коэффициентов СЛАУ читается из файла lr5_in.txt,
// результаты (треугольная матрица и количество строк) записываются
// в файл lr5_out.txt.
// Формат входного файла:
// # n C
// 3 0.5
// 2 -1 3 8
// ...
int runPart3()
{
    ifstream fin("lr5_in.txt");
    if (!fin.is_open()) {
        cout << "Не удалось открыть файл lr5_in.txt" << endl;
        return 1;
    }

    string header;
    getline(fin, header);          // строка-комментарий

    int n = 0;
    double c = 0.0;
    if (!(fin >> n >> c) || n < 1) {
        cout << "Неверный формат входного файла" << endl;
        fin.close();
        return 2;
    }

    Matrix A(n, vector<double>(n + 1));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= n; ++j) {
            if (!(fin >> A[i][j])) {
                cout << "Недостаточно данных в файле" << endl;
                fin.close();
                return 3;
            }
        }
    }
    fin.close();

    int count = CountRowsLessMean(A, c);
    Matrix B = A;
    ToTriangle(B);

    ofstream fout("lr5_out.txt");
    if (!fout.is_open()) {
        cout << "Не удалось открыть файл lr5_out.txt" << endl;
        return 4;
    }

    fout << "# Лабораторная работа №6, часть 3 (ЛР5, вариант 11)" << endl;
    fout << "# Размер системы n = " << n << ", C = " << c << endl << endl;

    fout << "Исходная матрица:" << endl;
    PrintMatr(fout, A);

    fout << endl << "Количество строк со средним меньше " << c
         << ": " << count << endl;

    fout << endl << "Матрица после приведения к треугольному виду:" << endl;
    PrintMatr(fout, B);

    fout.close();

    cout << "Результаты записаны в файл lr5_out.txt" << endl;
    return 0;
}

// ==================== Входные файлы и меню ====================

// Записать файл с тестовыми данными, если его ещё нет
void writeIfMissing(const char *name, const char *content)
{
    ifstream fin(name);
    if (fin.is_open()) {
        fin.close();
        return;
    }
    ofstream fout(name);
    fout << content;
}

void createDefaultInputs()
{
    writeIfMissing("lr1_in.txt",
                   "# alpha (в градусах)\n"
                   "#------------\n"
                   "30\n45\n60\n120\n210\n300\n");
    writeIfMissing("lr4_in.txt", "# N a b\n12 -1.0 1.0\n");
    writeIfMissing("lr5_in.txt",
                   "# n C\n4 0.5\n"
                   "2 -1 3 8 5\n"
                   "-1 4 2 5 7\n"
                   "3 2 -5 1 -6\n"
                   "1 1 1 4 9\n");
}

void printMenu()
{
    cout << "\nВыберите часть работы:" << endl;
    cout << "  1 - ЛР1: расчёт по формулам" << endl;
    cout << "  2 - ЛР4: обработка массива" << endl;
    cout << "  3 - ЛР5: приведение матрицы к треугольному виду" << endl;
    cout << "  0 - выход" << endl;
    cout << "Ваш выбор: ";
}

int main()
{
    setlocale(LC_ALL, "RU");
    srand(time(0));
    createDefaultInputs();

    cout << "Лабораторная работа №6. Файлы. Вариант 11" << endl;

    int choice = -1;
    while (choice != 0) {
        printMenu();
        if (!(cin >> choice)) {
            break;
        }
        switch (choice) {
        case 1:
            runPart1();
            break;
        case 2:
            runPart2();
            break;
        case 3:
            runPart3();
            break;
        case 0:
            break;
        default:
            cout << "Неверный выбор." << endl;
            break;
        }
    }

    return 0;
}
