// Лабораторная работа №1. Линейные программы. Вариант 11
// z1 = (1 - 2*sin^2(a)) / (1 + sin(2a))
// z2 = (1 - tg(a)) / (1 + tg(a))
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

const double PI = 3.14159265358979323846;

int main()
{
    setlocale(LC_ALL, "RU");

    cout << "Лабораторная работа №1. Вариант 11" << endl;
    cout << "Линейные программы" << endl << endl;

    double alphaDeg;                        // угол в градусах
    cout << "Введите значение параметра alpha (в градусах): ";
    if (!(cin >> alphaDeg)) {
        cout << "Ошибка: введено не число." << endl;
        return 1;
    }

    double alpha = alphaDeg * PI / 180.0;   // угол в радианах
    double sinA = sin(alpha);
    double cosA = cos(alpha);
    double sin2A = sin(2.0 * alpha);
    double tgA = tan(alpha);

    // Проверка области допустимых значений:
    // 1 + sin(2a) != 0;  cos(a) != 0 (существует tg);  1 + tg(a) != 0
    if (fabs(1.0 + sin2A) < 1e-12 || fabs(cosA) < 1e-12 || fabs(1.0 + tgA) < 1e-12) {
        cout << "Функция не определена для заданного параметра alpha." << endl;
        return 0;
    }

    // Значение по первой формуле (без функции tg)
    double z1 = (1.0 - 2.0 * sinA * sinA) / (1.0 + sin2A);
    // Значение по второй формуле (через tg)
    double z2 = (1.0 - tgA) / (1.0 + tgA);

    // Устранение "отрицательного нуля" при выводе
    if (fabs(z1) < 1e-9) z1 = 0.0;
    if (fabs(z2) < 1e-9) z2 = 0.0;

    cout << fixed << setprecision(6);
    cout << "\nРезультат работы программы:" << endl;
    cout << "alpha = " << alphaDeg << " град (" << alpha << " рад)" << endl;
    cout << "z1 = " << z1 << endl;
    cout << "z2 = " << z2 << endl;
    cout << "|z1 - z2| = " << fabs(z1 - z2) << endl;

    if (fabs(z1 - z2) < 1e-9)
        cout << "Значения по обеим формулам совпадают." << endl;
    else
        cout << "Значения по обеим формулам различаются (проверьте ОДЗ)." << endl;

    return 0;
}
