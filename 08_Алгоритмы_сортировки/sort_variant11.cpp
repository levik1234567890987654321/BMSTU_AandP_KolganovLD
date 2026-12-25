// Лабораторная работа "Алгоритмы сортировки". Вариант 11.
// Обязательная часть: сортировка выбором, пузырьковая (с флагом) и вставками
// для массивов int и double; ввод с клавиатуры и из файла; проверка isSorted.
// Исследовательская часть: замеры времени (chrono) на N = 1000, 5000, 20000,
// 50000, почти отсортированный массив.
// Вариант 11: массив слов сортируется по длине, при равной длине - по алфавиту;
// показана устойчивость сортировок.
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <iomanip>
#include <cmath>
#include <algorithm>

using namespace std;

// ---------------------- Алгоритмы сортировки ----------------------

template <typename T, typename Less>
void selectionSort(T *a, int n, Less less)
{
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (less(a[j], a[minIndex])) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(a[i], a[minIndex]);
        }
    }
}

template <typename T, typename Less>
void bubbleSort(T *a, int n, Less less)
{
    bool swapped = true;
    for (int pass = 0; swapped && pass < n - 1; ++pass) {
        swapped = false;
        for (int j = 0; j < n - 1 - pass; ++j) {
            if (less(a[j + 1], a[j])) {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
    }
}

template <typename T, typename Less>
void insertionSort(T *a, int n, Less less)
{
    for (int i = 1; i < n; ++i) {
        T key = a[i];
        int j = i - 1;
        while (j >= 0 && less(key, a[j])) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
    }
}

// Проверка упорядоченности по возрастанию
template <typename T, typename Less>
bool isSorted(const T *a, int n, Less less)
{
    for (int i = 1; i < n; ++i) {
        if (less(a[i], a[i - 1])) {
            return false;
        }
    }
    return true;
}

// ---------------------- Вспомогательные функции ----------------------

// Загрузка массива int из файла: первая строка - n, вторая - элементы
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

// Вывод массива (не более 30 элементов)
template <typename T>
void printArray(const T *a, int n, const char *title)
{
    cout << title << ": ";
    int limit = n < 30 ? n : 30;
    for (int i = 0; i < limit; ++i) {
        cout << a[i] << " ";
    }
    if (n > limit) {
        cout << "...";
    }
    cout << endl;
}

// Замер времени: 5 прогонов, возвращается среднее в миллисекундах
template <typename T, typename SortFunc, typename Less>
double measureAverage(SortFunc sortFunction, const vector<T> &source,
                      int n, Less less, int runs, bool &ok)
{
    double total = 0.0;
    ok = true;
    for (int r = 0; r < runs; ++r) {
        vector<T> working = source;
        auto start = chrono::steady_clock::now();
        sortFunction(working.data(), n, less);
        auto finish = chrono::steady_clock::now();
        if (!isSorted(working.data(), n, less)) {
            ok = false;
        }
        total += chrono::duration<double, milli>(finish - start).count();
    }
    return total / runs;
}

// ---------------------- Вариант 11: слова ----------------------

// Длина строки в символах (UTF-8: байты-продолжения не считаются)
std::size_t charLength(const std::string &s)
{
    std::size_t len = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) {
            ++len;
        }
    }
    return len;
}

struct Word {
    string text;
    int originalIndex;          // исходная позиция (для проверки устойчивости)
};

// Полный ключ варианта: по длине, при равенстве - по алфавиту
bool wordLess(const Word &a, const Word &b)
{
    if (charLength(a.text) != charLength(b.text)) {
        return charLength(a.text) < charLength(b.text);
    }
    return a.text < b.text;
}

// Прототип функции проверки устойчивости
bool isStableOrder(const vector<Word> &data);

// Ключ только по длине - для демонстрации устойчивости
bool lengthLess(const Word &a, const Word &b)
{
    return charLength(a.text) < charLength(b.text);
}

void runVariant()
{
    cout << "\n===== ВАРИАНТ 11. Сортировка слов по длине и алфавиту =====" << endl;

    vector<string> words = {"кот", "слон", "дом", "тигр", "осень",
                            "бор", "енот", "лес", "весна", "зубр"};
    const int n = (int)words.size();

    // Демонстрация устойчивости: ключ - только длина
    cout << "\n1. Проверка устойчивости (ключ - только длина слова):" << endl;
    vector<Word> byLength(n);
    for (int i = 0; i < n; ++i) {
        byLength[i].text = words[i];
        byLength[i].originalIndex = i;
    }
    cout << "   Исходный порядок: ";
    for (int i = 0; i < n; ++i) cout << byLength[i].text << " ";
    cout << endl;

    vector<Word> a1 = byLength, a2 = byLength, a3 = byLength;
    bubbleSort(a1.data(), n, lengthLess);
    insertionSort(a2.data(), n, lengthLess);
    selectionSort(a3.data(), n, lengthLess);

    cout << "   Пузырёк:    ";
    for (int i = 0; i < n; ++i) cout << a1[i].text << " ";
    cout << "(устойчива: " << (isStableOrder(a1) ? "да" : "нет") << ")" << endl;
    cout << "   Вставки:    ";
    for (int i = 0; i < n; ++i) cout << a2[i].text << " ";
    cout << "(устойчива: " << (isStableOrder(a2) ? "да" : "нет") << ")" << endl;
    cout << "   Выбором:    ";
    for (int i = 0; i < n; ++i) cout << a3[i].text << " ";
    cout << "(устойчива: " << (isStableOrder(a3) ? "да" : "нет") << ")" << endl;

    // Основной результат варианта: длина, затем алфавит
    cout << "\n2. Сортировка по длине, при равной длине - по алфавиту:" << endl;
    vector<Word> result(n);
    for (int i = 0; i < n; ++i) {
        result[i].text = words[i];
        result[i].originalIndex = i;
    }
    bubbleSort(result.data(), n, wordLess);

    for (int i = 0; i < n; ++i) {
        cout << "   " << setw(2) << i + 1 << ". " << setw(8)
             << left << result[i].text << right
             << " (длина " << charLength(result[i].text) << ")" << endl;
    }
    cout << "   Массив упорядочен: "
         << (isSorted(result.data(), n, wordLess) ? "да" : "нет") << endl;
}

bool isStableOrder(const vector<Word> &data)
{
    for (int i = 1; i < (int)data.size(); ++i) {
        if (charLength(data[i].text) == charLength(data[i - 1].text) &&
            data[i].originalIndex < data[i - 1].originalIndex) {
            return false;
        }
    }
    return true;
}


// Дополнение строки пробелами до ширины w (учёт многобайтовых символов UTF-8)
std::string padTo(const std::string &s, std::size_t w)
{
    std::size_t len = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80)
            ++len;
    std::string r = s;
    while (len < w) { r += ' '; ++len; }
    return r;
}

// Если файла array.txt нет, создать его с тестовым массивом
void ensureArrayFile()
{
    ifstream fin("array.txt");
    if (fin.is_open()) {
        fin.close();
        return;
    }
    ofstream fout("array.txt");
    fout << "20\n"
         << "42 -7 19 3 -88 1 56 23 9 71 5 30 -64 12 99 0 17 -25 50 33\n";
}

int main()
{
    setlocale(LC_ALL, "RU");
    ensureArrayFile();
    cout << "Лабораторная работа. Алгоритмы сортировки. Вариант 11" << endl;

    // ---------- Задача 1: три сортировки, ввод из файла или с клавиатуры ----------
    cout << "\n===== ЗАДАЧА 1. Три алгоритма сортировки =====" << endl;

    vector<int> data;
    if (loadArray("array.txt", data)) {
        cout << "Массив загружен из файла array.txt (n = " << data.size() << ")" << endl;
    }
    else {
        int n = 0;
        cout << "Файл array.txt не найден. Введите количество элементов: ";
        cin >> n;
        if (n <= 0) {
            cout << "Некорректная длина массива." << endl;
            return 1;
        }
        data.resize(n);
        cout << "Введите " << n << " целых чисел: ";
        for (int i = 0; i < n; ++i) {
            cin >> data[i];
        }
    }

    const int n = (int)data.size();
    auto ascending = [](int a, int b) { return a < b; };

    printArray(data.data(), n, "\nИсходный массив");

    vector<int> v1 = data, v2 = data, v3 = data;
    selectionSort(v1.data(), n, ascending);
    bubbleSort(v2.data(), n, ascending);
    insertionSort(v3.data(), n, ascending);

    printArray(v1.data(), n, "Выбором");
    printArray(v2.data(), n, "Пузырьком");
    printArray(v3.data(), n, "Вставками");
    cout << "Результаты совпадают: "
         << ((v1 == v2 && v2 == v3) ? "да" : "нет") << endl;
    cout << "Массивы упорядочены: "
         << (isSorted(v1.data(), n, ascending) &&
             isSorted(v2.data(), n, ascending) &&
             isSorted(v3.data(), n, ascending) ? "да" : "нет") << endl;

    // Проверка работы алгоритмов на массиве типа double
    vector<double> doubles = {2.5, -1.25, 0.0, 7.75, -3.5, 1.125};
    auto doubleLess = [](double a, double b) { return a < b; };
    bubbleSort(doubles.data(), (int)doubles.size(), doubleLess);
    cout << "\nМассив double после пузырьковой сортировки: ";
    for (double value : doubles) {
        cout << value << " ";
    }
    cout << "(упорядочен: "
         << (isSorted(doubles.data(), (int)doubles.size(), doubleLess) ? "да" : "нет")
         << ")" << endl;

    // ---------- Задача 2-3: замеры времени ----------
    cout << "\n===== ЗАДАЧА 2-3. Замеры времени (5 прогонов) =====" << endl;

    const int sizes[] = {1000, 5000, 20000, 50000};
    const int maxN = 50000;
    vector<int> base(maxN);

    mt19937 gen(2026);
    uniform_int_distribution<int> dist(0, 1000000);
    for (int i = 0; i < maxN; ++i) {
        base[i] = dist(gen);
    }

    cout << padTo("N", 8) << padTo("выбор", 16) << padTo("пузырёк", 16) << padTo("вставки", 16) << endl;
    cout << "---------------------------------------------------" << endl;

    bool allOk = true;
    for (int size : sizes) {
        vector<int> part(base.begin(), base.begin() + size);
        bool ok = true;

        double t1 = measureAverage<int>(
            [](int *a, int n, decltype(ascending) less) {
                selectionSort(a, n, less);
            }, part, size, ascending, 5, ok);
        allOk = allOk && ok;

        double t2 = measureAverage<int>(
            [](int *a, int n, decltype(ascending) less) {
                bubbleSort(a, n, less);
            }, part, size, ascending, 5, ok);
        allOk = allOk && ok;

        double t3 = measureAverage<int>(
            [](int *a, int n, decltype(ascending) less) {
                insertionSort(a, n, less);
            }, part, size, ascending, 5, ok);
        allOk = allOk && ok;

        cout << setw(8) << size
             << setw(16) << fixed << setprecision(3) << t1
             << setw(16) << t2
             << setw(16) << t3 << endl;
    }

    // Почти отсортированный массив: 1% элементов переставлен случайно
    cout << "\nПочти отсортированный массив (N = 20000, 1% перестановок):" << endl;
    vector<int> almost(base.begin(), base.begin() + 20000);
    sort(almost.begin(), almost.end());          // эталон для подготовки данных
    uniform_int_distribution<int> indexDist(0, 19999);
    for (int k = 0; k < 200; ++k) {
        swap(almost[indexDist(gen)], almost[indexDist(gen)]);
    }

    bool ok = true;
    double a1 = measureAverage<int>(
        [](int *a, int n, decltype(ascending) less) { selectionSort(a, n, less); },
        almost, 20000, ascending, 5, ok);
    double a2 = measureAverage<int>(
        [](int *a, int n, decltype(ascending) less) { bubbleSort(a, n, less); },
        almost, 20000, ascending, 5, ok);
    double a3 = measureAverage<int>(
        [](int *a, int n, decltype(ascending) less) { insertionSort(a, n, less); },
        almost, 20000, ascending, 5, ok);

    cout << padTo("N", 8) << padTo("выбор", 16) << padTo("пузырёк", 16) << padTo("вставки", 16) << endl;
    cout << "---------------------------------------------------" << endl;
    cout << setw(8) << 20000
         << setw(16) << fixed << setprecision(3) << a1
         << setw(16) << a2
         << setw(16) << a3 << endl;

    // ---------- Вариант 11 ----------
    runVariant();

    return allOk ? 0 : 2;
}
