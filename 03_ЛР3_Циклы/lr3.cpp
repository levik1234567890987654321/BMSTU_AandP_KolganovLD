// Лабораторная работа №3. Организация циклов. Вариант 11
// Задание 1: таблица значений функции из ЛР2 (задание 1).
// Задание 2: 10 "выстрелов" по мишени из ЛР2 (задание 2).
// Задание 3: таблица значений Arcth(x) = 1/x + 1/(3x^3) + 1/(5x^5) + ...
#include <iostream>
#include <cmath>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

// Функция из лабораторной работы №2 (задание 1)
double f(double x)
{
    if (x <= -2.0)  return -x - 2.0;
    if (x <= 0.0)   return sqrt(1.0 - (x + 1.0) * (x + 1.0));
    if (x <= 1.0)   return 1.0;
    if (x <= 2.0)   return 3.0 - 2.0 * x;
    return -1.0;
}

// Проверка попадания точки в область из лабораторной работы №2 (задание 2)
bool inTarget(double x, double y, double R)
{
    bool quarterCircle = (x >= 0.0) && (y >= 0.0) && (x * x + y * y <= R * R);
    bool triangle = (x <= 0.0) && (y <= 0.0) && (x + y >= -R);
    return quarterCircle || triangle;
}

int main()
{
    setlocale(LC_ALL, "RU");
    srand(time(0));

    cout << "Лабораторная работа №3. Вариант 11" << endl;

    // ---------------- Задание 1 ----------------
    cout << "\n===== ЗАДАНИЕ 1. Таблица значений функции =====" << endl;
    double Xn, Xk, dx;
    cout << "Введите Xнач: ";  cin >> Xn;
    cout << "Введите Xкон: ";  cin >> Xk;
    cout << "Введите шаг dx: "; cin >> dx;

    if (dx <= 0.0 || Xk < Xn) {
        cout << "Некорректные границы интервала или шаг." << endl;
        return 1;
    }

    cout << endl << setw(10) << "x" << setw(15) << "y" << endl;
    cout << "---------------------------" << endl;
    for (double x = Xn; x <= Xk + 1e-9; x += dx) {
        cout << setw(10) << fixed << setprecision(4) << x
             << setw(15) << setprecision(6) << f(x) << endl;
    }

    // ---------------- Задание 2 ----------------
    cout << "\n===== ЗАДАНИЕ 2. Стрельба по мишени =====" << endl;
    double R;
    cout << "Введите радиус R: ";
    cin >> R;

    int hits = 0;
    for (int shot = 1; shot <= 10; ++shot) {
        double px = -R + (double)rand() / RAND_MAX * 2.0 * R;
        double py = -R + (double)rand() / RAND_MAX * 2.0 * R;
        bool hit = inTarget(px, py, R);
        if (hit) ++hits;
        cout << "Выстрел " << setw(2) << shot << ": X=" << setw(6)
             << fixed << setprecision(2) << px
             << " Y=" << setw(6) << py << " - "
             << (hit ? "Попадает" : "Не попадает") << endl;
    }
    cout << "Всего попаданий: " << hits << " из 10" << endl;

    // ---------------- Задание 3 ----------------
    cout << "\n===== ЗАДАНИЕ 3. Ряд для Arcth(x) =====" << endl;
    double An, Ak, dxx, eps;
    cout << "Введите Xнач (|x| > 1): "; cin >> An;
    cout << "Введите Xкон (|x| > 1): "; cin >> Ak;
    cout << "Введите шаг dx: ";        cin >> dxx;
    cout << "Введите точность eps: ";  cin >> eps;

    bool sameSign = (An * Ak > 0.0);
    if (dxx <= 0.0 || Ak < An || !sameSign ||
        fabs(An) <= 1.0 || fabs(Ak) <= 1.0) {
        cout << "Некорректные данные: нужно Xкон >= Xнач, шаг > 0 "
             << "и |x| > 1 на всём интервале." << endl;
        return 1;
    }

    cout << endl << setw(10) << "x" << setw(16) << "Arcth(x)"
         << setw(10) << "N" << setw(16) << "check" << endl;
    cout << "----------------------------------------------------" << endl;

    for (double x = An; x <= Ak + 1e-9; x += dxx) {
        double a = 1.0 / x;          // первый член ряда (n = 0)
        double sum = a;
        int n = 0;                   // номер последнего добавленного члена
        int terms = 1;               // количество просуммированных членов

        // Второй цикл - с постусловием: вычисление элементов ряда
        do {
            // a(n+1) = a(n) * (2n+1) / ((2n+3) * x^2)
            a *= (2.0 * n + 1.0) / ((2.0 * n + 3.0) * x * x);
            ++n;
            sum += a;
            ++terms;
        } while (fabs(a) >= eps);

        double check = 0.5 * log((x + 1.0) / (x - 1.0));

        cout << setw(10) << fixed << setprecision(3) << x
             << setw(16) << setprecision(8) << sum
             << setw(10) << terms
             << setw(16) << setprecision(8) << check << endl;
    }

    return 0;
}
