// Лабораторная работа №4. Одномерные массивы. Вариант 11
// 1. Номер минимального по модулю элемента.
// 2. Сумма модулей элементов, расположенных после первого отрицательного элемента.
// 3. Сжать массив, удалив элементы, величина которых лежит в интервале [a, b];
//    освободившиеся в конце элементы заполнить нулями.
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <iomanip>

using namespace std;

int main()
{
    setlocale(LC_ALL, "RU");
    srand(time(0));

    cout << "Лабораторная работа №4. Вариант 11" << endl;

    int N;
    cout << "Введите количество элементов массива N (5-30): ";
    cin >> N;
    if (N > 30) N = 30;
    else if (N < 5) N = 5;

    // Формирование массива случайными числами из диапазона [-5.0; 5.0]
    vector<double> mass(N);
    for (int i = 0; i < N; ++i) {
        mass[i] = -5.0 + (double)rand() / RAND_MAX * 10.0;
    }

    cout << fixed << setprecision(3);
    cout << "\nНачальное состояние массива:" << endl;
    for (int i = 0; i < N; ++i) {
        cout << setw(8) << mass[i];
    }
    cout << endl;

    // 1. Номер минимального по модулю элемента (нумерация с 1)
    int minIndex = 0;
    for (int i = 1; i < N; ++i) {
        if (fabs(mass[i]) < fabs(mass[minIndex])) {
            minIndex = i;
        }
    }
    cout << "\n1. Номер минимального по модулю элемента: " << minIndex + 1
         << " (значение " << mass[minIndex] << ")" << endl;

    // 2. Сумма модулей элементов после первого отрицательного элемента
    int firstNeg = -1;
    for (int i = 0; i < N; ++i) {
        if (mass[i] < 0.0) {
            firstNeg = i;
            break;
        }
    }
    if (firstNeg == -1) {
        cout << "2. В массиве нет отрицательных элементов, сумма не определена: 0.000"
             << endl;
    }
    else if (firstNeg == N - 1) {
        cout << "2. Первый отрицательный элемент - последний в массиве, "
             << "после него элементов нет. Сумма = 0.000" << endl;
    }
    else {
        double sumAbs = 0.0;
        for (int i = firstNeg + 1; i < N; ++i) {
            sumAbs += fabs(mass[i]);
        }
        cout << "2. Первый отрицательный элемент: mass[" << firstNeg + 1
             << "] = " << mass[firstNeg] << endl;
        cout << "   Сумма модулей элементов после него: " << sumAbs << endl;
    }

    // 3. Сжатие: удаление элементов, попадающих в интервал [a, b]
    double a, b;
    cout << "\nВведите границы интервала a и b: ";
    cin >> a >> b;
    if (a > b) {
        double t = a;
        a = b;
        b = t;
    }

    vector<double> result(N);
    int j = 0;                          // номер первой свободной позиции
    for (int i = 0; i < N; ++i) {
        bool inside = (mass[i] >= a) && (mass[i] <= b);
        if (!inside) {
            result[j] = mass[i];
            ++j;
        }
    }
    for (int i = j; i < N; ++i) {
        result[i] = 0.0;                // освободившиеся элементы - нули
    }

    cout << "\nКонечное состояние массива:" << endl;
    for (int i = 0; i < N; ++i) {
        cout << setw(8) << result[i];
    }
    cout << "\nУдалено элементов: " << (N - j) << endl;

    return 0;
}
