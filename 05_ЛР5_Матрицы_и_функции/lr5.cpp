// Лабораторная работа №5. Двумерные массивы и функции. Вариант 11
// 1. Коэффициенты СЛАУ заданы прямоугольной матрицей. С помощью допустимых
//    преобразований привести систему к треугольному виду.
// 2. Найти количество строк, среднее арифметическое элементов которых
//    меньше заданной величины.
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <iomanip>

using namespace std;

typedef vector<vector<double> > Matrix;

// Формирование прямоугольной матрицы n x (n+1) случайными числами [-9; 9]
Matrix MakeMatr(int n)
{
    Matrix matr(n, vector<double>(n + 1));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= n; ++j) {
            matr[i][j] = (double)(rand() % 19 - 9);
        }
    }
    return matr;
}

// Вывод матрицы на экран
void PrintMatr(const Matrix &matr)
{
    int nRow = (int)matr.size();
    int nCol = nRow > 0 ? (int)matr[0].size() : 0;
    for (int i = 0; i < nRow; ++i) {
        for (int j = 0; j < nCol; ++j) {
            cout << setw(10) << fixed << setprecision(3) << matr[i][j];
        }
        cout << endl;
    }
}

// Приведение системы к треугольному виду (прямой ход метода Гаусса)
void ToTriangle(Matrix &matr)
{
    int n = (int)matr.size();

    for (int k = 0; k < n; ++k) {
        // Выбор ведущей строки: максимальный по модулю элемент в столбце k
        int pivot = k;
        for (int i = k + 1; i < n; ++i) {
            if (fabs(matr[i][k]) > fabs(matr[pivot][k])) {
                pivot = i;
            }
        }
        if (fabs(matr[pivot][k]) < 1e-12) {
            continue;                   // столбец нулевой - преобразования не нужны
        }
        if (pivot != k) {
            swap(matr[k], matr[pivot]); // допустимое преобразование: перестановка строк
        }

        // Обнуление элементов ниже ведущего (вычитание строки, умноженной на число)
        for (int i = k + 1; i < n; ++i) {
            double coef = matr[i][k] / matr[k][k];
            for (int j = k; j <= n; ++j) {
                matr[i][j] -= coef * matr[k][j];
            if (fabs(matr[i][j]) < 1e-12) matr[i][j] = 0.0;
            }
        }
    }
}

// Количество строк, среднее арифметическое элементов которых меньше величины c
int CountRowsLessMean(const Matrix &matr, double c)
{
    int nRow = (int)matr.size();
    if (nRow == 0) {
        return 0;
    }
    // Для среднего используем только коэффициенты при неизвестных (n столбцов),
    // не включая столбец свободных членов.
    int nCol = (int)matr[0].size() - 1;
    int count = 0;

    for (int i = 0; i < nRow; ++i) {
        double sum = 0.0;
        for (int j = 0; j < nCol; ++j) {
            sum += matr[i][j];
        }
        double mean = sum / nCol;
        if (mean < c) {
            ++count;
            cout << "   Строка " << i + 1 << ": среднее = "
                 << fixed << setprecision(3) << mean << " < " << c << endl;
        }
    }
    return count;
}

int main()
{
    setlocale(LC_ALL, "RU");
    srand(time(0));

    cout << "Лабораторная работа №5. Вариант 11" << endl;
    cout << "Размер системы N (количество уравнений): ";
    int n;
    cin >> n;
    if (n < 1 || n > 10) {
        cout << "Размер должен быть от 1 до 10." << endl;
        return 1;
    }

    Matrix A = MakeMatr(n);

    cout << "\nИсходная матрица коэффициентов (n x (n+1)):" << endl;
    PrintMatr(A);

    // Количество строк с малым средним считаем по исходной матрице
    double c;
    cout << "\nВведите величину C для сравнения со средним арифметическим: ";
    cin >> c;
    cout << "\nСтроки, среднее арифметическое которых меньше " << c << ":" << endl;
    int count = CountRowsLessMean(A, c);
    cout << "Количество таких строк: " << count << endl;

    // Приведение к треугольному виду
    cout << "\nМатрица после приведения к треугольному виду:" << endl;
    ToTriangle(A);
    PrintMatr(A);

    // Проверка: под главной диагональю должны быть нули
    bool triangle = true;
    for (int i = 1; i < n && triangle; ++i) {
        for (int j = 0; j < i; ++j) {
            if (fabs(A[i][j]) > 1e-9) {
                triangle = false;
                break;
            }
        }
    }
    cout << (triangle ? "\nМатрица приведена к треугольному виду."
                      : "\nНе удалось получить треугольный вид.") << endl;

    return 0;
}
