// Лабораторная работа «Рекурсивные алгоритмы». Вариант 11.
// Программа объединяет обязательные задачи и задание варианта:
//   1 - факториал n! и сумма цифр натурального числа (без циклов);
//   2 - Ханойские башни с подсчётом ходов;
//   3 - быстрая сортировка (схема Ломуто) и сравнение с сортировкой выбором;
//   4 - вариант 11: сумма элементов матрицы по строкам без циклов
//       и максимум на побочной диагонали.
#include <iostream>
#include <fstream>
#include <random>
#include <chrono>
#include <iomanip>
#include <vector>
#include <cstdlib>

using namespace std;

// ==================== Задача 1 ====================

// Факториал: базовый случай n <= 1, рекурсивный - n * (n-1)!
long long factorial(int n)
{
    if (n <= 1) {
        return 1;
    }
    return (long long)n * factorial(n - 1);
}

// Сумма цифр: база - однозначное число, рекурсия - последняя цифра + остальное
int digitSum(long long x)
{
    if (x < 10) {
        return (int)x;
    }
    return (int)(x % 10) + digitSum(x / 10);
}

int runTask1()
{
    cout << "Лабораторная работа. Рекурсивные алгоритмы. Задача 1" << endl;

    int n;
    cout << "\nВведите n (n >= 0) для вычисления n!: ";
    if (!(cin >> n) || n < 0) {
        cout << "Некорректный ввод: n должно быть целым и n >= 0." << endl;
        return 1;
    }
    cout << "factorial(" << n << ") = " << factorial(n) << endl;

    long long x;
    cout << "\nВведите натуральное число для суммы цифр: ";
    if (!(cin >> x) || x <= 0) {
        cout << "Некорректный ввод: число должно быть натуральным." << endl;
        return 1;
    }
    cout << "Сумма цифр числа " << x << " = " << digitSum(x) << endl;

    return 0;
}

// ==================== Задача 2 ====================

long long moves = 0;              // счётчик ходов

// n - число дисков, from - исходный стержень, to - целевой, via - вспомогательный
void hanoi(int n, int from, int to, int via)
{
    if (n == 0) {
        return;                   // базовый случай: переносить нечего
    }
    hanoi(n - 1, from, via, to);  // переносим n-1 диск на вспомогательный стержень
    cout << from << " -> " << to << endl;
    ++moves;
    hanoi(n - 1, via, to, from);  // возвращаем n-1 диск на целевой стержень
}

int runTask2()
{
    cout << "Лабораторная работа. Рекурсивные алгоритмы. Задача 2" << endl;

    int n;
    cout << "\nВведите количество дисков n (n >= 1): ";
    if (!(cin >> n) || n < 1) {
        cout << "Некорректный ввод." << endl;
        return 1;
    }

    moves = 0;
    cout << "\nПоследовательность ходов:" << endl;
    hanoi(n, 1, 3, 2);

    long long expected = (1LL << n) - 1;   // 2^n - 1
    cout << "\nВсего ходов: " << moves
         << " (ожидалось 2^n - 1 = " << expected << ")" << endl;

    return 0;
}

// ==================== Задача 3 ====================

// Разбиение по схеме Ломуто: опорный элемент - последний, r включительно
int partitionLomuto(int *a, int l, int r)
{
    int pivot = a[r];
    int i = l - 1;
    for (int j = l; j < r; ++j) {
        if (a[j] <= pivot) {
            ++i;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[r]);
    return i + 1;                 // позиция опорного элемента
}

// Быстрая сортировка
void quickSort(int *a, int l, int r)
{
    if (l >= r) {
        return;                   // база: 0 или 1 элемент
    }
    int p = partitionLomuto(a, l, r);
    quickSort(a, l, p - 1);
    quickSort(a, p + 1, r);
}

// Сортировка выбором (для сравнения)
void selectionSort(int *a, int n)
{
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (a[j] < a[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(a[i], a[minIndex]);
        }
    }
}

// Проверка упорядоченности массива по возрастанию
bool isSorted(const int *a, int n)
{
    for (int i = 1; i < n; ++i) {
        if (a[i - 1] > a[i]) {
            return false;
        }
    }
    return true;
}

// Загрузка массива из файла array.txt: первая строка - n, вторая - элементы
bool loadArray(const char *name, vector<int> &data)
{
    ifstream fin(name);
    if (!fin.is_open()) {
        return false;
    }
    int n = 0;
    if (!(fin >> n) || n <= 0) {
        return false;
    }
    data.resize(n);
    for (int i = 0; i < n; ++i) {
        if (!(fin >> data[i])) {
            return false;
        }
    }
    fin.close();
    return true;
}

// Замер времени сортировки: возвращает время в миллисекундах
template <typename SortFunc>
double measure(SortFunc sortFunction, vector<int> source, int n)
{
    vector<int> working = source;
    auto start = chrono::steady_clock::now();
    sortFunction(working.data(), n);
    auto finish = chrono::steady_clock::now();
    if (!isSorted(working.data(), n)) {
        return -1.0;              // признак ошибки сортировки
    }
    return chrono::duration<double, milli>(finish - start).count();
}

int runTask3()
{
    cout << "Лабораторная работа. Рекурсивные алгоритмы. Задача 3" << endl;
    cout << "Сравнение быстрой сортировки и сортировки выбором" << endl << endl;

    // 1. Сортировка массива, прочитанного из файла
    vector<int> fromFile;
    if (loadArray("array.txt", fromFile)) {
        cout << "Массив загружен из файла array.txt, элементов: "
             << fromFile.size() << endl;

        vector<int> a = fromFile;
        quickSort(a.data(), 0, (int)a.size() - 1);
        cout << "Первые 10 элементов после quickSort: ";
        for (int i = 0; i < 10 && i < (int)a.size(); ++i) {
            cout << a[i] << " ";
        }
        cout << endl << "Массив упорядочен: "
             << (isSorted(a.data(), (int)a.size()) ? "да" : "нет") << endl << endl;
    }
    else {
        cout << "Файл array.txt не найден, массив формируется генератором."
             << endl << endl;
    }

    // 2. Замеры времени при различных N
    const int sizes[] = {1000, 5000, 20000};
    const int maxN = 20000;
    vector<int> base(maxN);

    mt19937 gen(42);
    uniform_int_distribution<int> dist(0, 1000000);
    for (int i = 0; i < maxN; ++i) {
        base[i] = dist(gen);
    }

    cout << setw(10) << "N" << setw(18) << "quickSort, мс"
         << setw(20) << "selectionSort, мс" << endl;
    cout << "----------------------------------------------" << endl;

    for (int size : sizes) {
        vector<int> part(base.begin(), base.begin() + size);
        double tQuick = measure([](int *a, int n) { quickSort(a, 0, n - 1); },
                                part, size);
        double tSel = measure(selectionSort, part, size);
        cout << setw(10) << size
             << setw(18) << fixed << setprecision(3) << tQuick
             << setw(20) << tSel << endl;
    }

    return 0;
}

// ==================== Вариант 11 ====================

typedef vector<vector<double> > Matrix;

// Рекурсивный ввод одной строки матрицы: заполняем элементы с j до n-1
void readRow(Matrix &matr, int i, int j, int n)
{
    if (j == n) {
        return;
    }
    cin >> matr[i][j];
    readRow(matr, i, j + 1, n);
}

// Рекурсивный ввод матрицы: строка за строкой
void readMatrix(Matrix &matr, int i, int n)
{
    if (i == n) {
        return;
    }
    readRow(matr, i, 0, n);
    readMatrix(matr, i + 1, n);
}

// Сумма элементов одной строки с позиции j (схема "первый + остальное")
double rowSum(const Matrix &matr, int i, int j, int n)
{
    if (j == n) {
        return 0.0;               // база: элементов не осталось
    }
    return matr[i][j] + rowSum(matr, i, j + 1, n);
}

// Сумма всех строк матрицы, начиная со строки i
double allRowsSum(const Matrix &matr, int i, int n)
{
    if (i == n) {
        return 0.0;
    }
    return rowSum(matr, i, 0, n) + allRowsSum(matr, i + 1, n);
}

// Максимум на побочной диагонали: элементы matr[i][n-1-i], начиная со строки i
double maxAntiDiagonal(const Matrix &matr, int i, int n)
{
    if (i == n - 1) {
        return matr[i][n - 1 - i];          // база: последний элемент диагонали
    }
    double rest = maxAntiDiagonal(matr, i + 1, n);
    double current = matr[i][n - 1 - i];
    return current > rest ? current : rest;
}

int runVariant()
{
    cout << "Лабораторная работа. Рекурсивные алгоритмы. Вариант 11" << endl;
    cout << "Сумма элементов матрицы по строкам без циклов" << endl << endl;

    int n;
    cout << "Введите размер квадратной матрицы n: ";
    if (!(cin >> n) || n < 1 || n > 20) {
        cout << "Некорректный размер матрицы." << endl;
        return 1;
    }

    Matrix matr(n, vector<double>(n));
    cout << "Введите " << n * n << " элементов матрицы по строкам:" << endl;
    readMatrix(matr, 0, n);

    cout << fixed << setprecision(3);
    cout << "\nИсходная матрица:" << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << setw(10) << matr[i][j];
        }
        cout << endl;
    }

    // Суммы по строкам выводятся рекурсивной функцией (без циклов в вычислении)
    cout << "\nСуммы элементов по строкам:" << endl;
    for (int i = 0; i < n; ++i) {
        cout << "Строка " << i + 1 << ": " << rowSum(matr, i, 0, n) << endl;
    }

    cout << "Сумма всех элементов матрицы: " << allRowsSum(matr, 0, n) << endl;
    cout << "Максимум на побочной диагонали: "
         << maxAntiDiagonal(matr, 0, n) << endl;

    return 0;
}

// ==================== файл данных и меню ====================

// Если файла array.txt нет, создать его с тестовым массивом
void ensureArrayFile()
{
    ifstream fin("array.txt");
    if (fin.is_open()) {
        fin.close();
        return;
    }
    ofstream fout("array.txt");
    fout << "15\n"
         << "42 7 19 3 88 1 56 23 9 71 5 30 64 12 99\n";
}

void printMenu()
{
    cout << "\nВыберите задачу:" << endl;
    cout << "  1 - факториал и сумма цифр" << endl;
    cout << "  2 - Ханойские башни" << endl;
    cout << "  3 - быстрая сортировка и замеры времени" << endl;
    cout << "  4 - вариант 11: сумма строк матрицы" << endl;
    cout << "  0 - выход" << endl;
    cout << "Ваш выбор: ";
}

int main()
{
    setlocale(LC_ALL, "RU");
    ensureArrayFile();

    cout << "Лабораторная работа. Рекурсивные алгоритмы. Вариант 11" << endl;

    int choice = -1;
    while (choice != 0) {
        printMenu();
        if (!(cin >> choice)) {
            break;
        }
        switch (choice) {
        case 1:
            runTask1();
            break;
        case 2:
            runTask2();
            break;
        case 3:
            runTask3();
            break;
        case 4:
            runVariant();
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
