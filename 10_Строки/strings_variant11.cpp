// Лабораторная работа №10. Строки. Вариант 11
// Задача 1: длина, переворот, подсчёт слов без библиотечных функций.
// Задача 2: поиск подстроки и замена всех вхождений с контролем буфера.
// Задача 3: слияние отсортированных массивов и безопасная конкатенация строк.
// Вариант 11: подсчёт частоты встречаемости каждого слова в строке.
#include <iostream>
#include <iomanip>
#include <clocale>

using namespace std;

// Длина строки в стиле C.
int myStrLen(const char s[])
{
    int n = 0;
    while (s[n] != '\0')
    {
        ++n;
    }
    return n;
}

// Переворот строки в том же буфере.
void myReverse(char s[])
{
    int i = 0;
    int j = myStrLen(s) - 1;
    while (i < j)
    {
        char t = s[i];
        s[i] = s[j];
        s[j] = t;
        ++i;
        --j;
    }
}

// Копирование строки с контролем размера приёмника.
void copyString(char dst[], int size, const char src[])
{
    if (size <= 0)
    {
        return;
    }
    int i = 0;
    while (i < size - 1 && src[i] != '\0')
    {
        dst[i] = src[i];
        ++i;
    }
    dst[i] = '\0';
}

// Пробел или табуляция.
bool isSpaceChar(char c)
{
    return c == ' ' || c == '\t';
}

// Подсчёт слов: слово — последовательность символов без пробелов.
int countWords(const char s[])
{
    int n = myStrLen(s);
    int i = 0;
    int words = 0;
    while (i < n)
    {
        while (i < n && isSpaceChar(s[i]))
        {
            ++i;
        }
        if (i < n)
        {
            ++words;
        }
        while (i < n && !isSpaceChar(s[i]))
        {
            ++i;
        }
    }
    return words;
}

// Поиск первого вхождения подстроки t в строку s.
int myStrStr(const char s[], const char t[])
{
    if (t[0] == '\0')
    {
        return 0;
    }
    const int ns = myStrLen(s);
    const int nt = myStrLen(t);
    if (nt > ns)
    {
        return -1;
    }
    for (int i = 0; i + nt <= ns; ++i)
    {
        int j = 0;
        while (j < nt && s[i + j] == t[j])
        {
            ++j;
        }
        if (j == nt)
        {
            return i;
        }
    }
    return -1;
}

// Замена всех непересекающихся вхождений t на r.
// Возвращает false, если результат не помещается в dst (dstSize — размер буфера).
bool replaceAll(const char s[], const char t[], const char r[],
                char dst[], int dstSize)
{
    if (dstSize <= 0)
    {
        return false;
    }
    const int ns = myStrLen(s);
    const int nt = myStrLen(t);
    const int nr = myStrLen(r);

    if (nt == 0)
    {
        if (ns + 1 > dstSize)
        {
            dst[0] = '\0';
            return false;
        }
        copyString(dst, dstSize, s);
        return true;
    }

    // Первый проход: вычисляем длину результата.
    int i = 0;
    int resultLen = 0;
    while (i < ns)
    {
        if (i + nt <= ns)
        {
            int j = 0;
            while (j < nt && s[i + j] == t[j])
            {
                ++j;
            }
            if (j == nt)
            {
                resultLen += nr;
                i += nt;
                continue;
            }
        }
        ++resultLen;
        ++i;
    }
    if (resultLen + 1 > dstSize)
    {
        dst[0] = '\0';
        return false;
    }

    // Второй проход: записываем результат.
    i = 0;
    int k = 0;
    while (i < ns)
    {
        if (i + nt <= ns)
        {
            int j = 0;
            while (j < nt && s[i + j] == t[j])
            {
                ++j;
            }
            if (j == nt)
            {
                for (int p = 0; p < nr; ++p)
                {
                    dst[k++] = r[p];
                }
                i += nt;
                continue;
            }
        }
        dst[k++] = s[i++];
    }
    dst[k] = '\0';
    return true;
}

// Слияние двух массивов, отсортированных по неубыванию.
void mergeSorted(const int a[], int n, const int b[], int m, int c[])
{
    int i = 0;
    int j = 0;
    int k = 0;
    while (i < n && j < m)
    {
        if (a[i] <= b[j])
        {
            c[k++] = a[i++];
        }
        else
        {
            c[k++] = b[j++];
        }
    }
    while (i < n)
    {
        c[k++] = a[i++];
    }
    while (j < m)
    {
        c[k++] = b[j++];
    }
}

// Безопасная конкатенация: size — полный размер буфера dest.
bool myConcat(char dest[], int size, const char src[])
{
    const int nd = myStrLen(dest);
    const int ns = myStrLen(src);
    if (nd + ns + 1 > size)
    {
        return false;
    }
    for (int i = 0; i <= ns; ++i)
    {
        dest[nd + i] = src[i];
    }
    return true;
}

// Сравнение двух строк в стиле C (для подсчёта слов).
int myStrCmp(const char a[], const char b[])
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0' && a[i] == b[i])
    {
        ++i;
    }
    return static_cast<unsigned char>(a[i]) -
           static_cast<unsigned char>(b[i]);
}

// Задача 1: демонстрация и краевые случаи.
void demoTask1()
{
    cout << "=== Задача 1: длина, переворот, слова ===" << endl;
    char line[256];
    cout << "Введите строку: ";
    cin.getline(line, sizeof(line));

    cout << "Исходная строка: \"" << line << "\"" << endl;
    cout << "Длина (myStrLen): " << myStrLen(line) << endl;
    cout << "Количество слов (countWords): " << countWords(line) << endl;
    char copy[256];
    copyString(copy, sizeof(copy), line);
    myReverse(copy);
    cout << "После myReverse: \"" << copy << "\"" << endl;

    cout << "\nКраевые случаи:" << endl;
    const char* tests[] = {"", "a", "   ", " ab  c "};
    for (int i = 0; i < 4; ++i)
    {
        char buf[64];
        copyString(buf, sizeof(buf), tests[i]);
        cout << "Строка: \"" << buf << "\" | длина: " << myStrLen(buf)
             << " | слов: " << countWords(buf);
        myReverse(buf);
        cout << " | переворот: \"" << buf << "\"" << endl;
    }
}

// Задача 2: поиск и замена подстроки.
void demoTask2()
{
    cout << "=== Задача 2: поиск и замена подстроки ===" << endl;
    char line[256];
    char pattern[64];
    char replacement[64];
    cout << "Введите строку: ";
    cin.getline(line, sizeof(line));
    cout << "Введите шаблон: ";
    cin.getline(pattern, sizeof(pattern));
    cout << "Введите замену: ";
    cin.getline(replacement, sizeof(replacement));
    int capacity;
    cout << "Введите размер буфера-приёмника (1-1024): ";
    cin >> capacity;
    cin.ignore(10000, '\n');
    if (capacity < 1 || capacity > 1024)
    {
        cout << "Ошибка: недопустимый размер буфера." << endl;
        return;
    }

    cout << "myStrStr: позиция = " << myStrStr(line, pattern) << endl;
    char result[1024];
    bool ok = replaceAll(line, pattern, replacement, result, capacity);
    if (ok)
    {
        cout << "Замена выполнена: \"" << result << "\"" << endl;
        cout << "Длина результата: " << myStrLen(result)
             << ", ёмкость буфера: " << capacity << endl;
    }
    else
    {
        cout << "Ошибка: результат не помещается в буфер ёмкостью "
             << capacity << "; буфер не изменён (пустая строка)." << endl;
    }
}

// Задача 3: автоматические тесты слияния и конкатенации.
void demoTask3()
{
    cout << "=== Задача 3: слияние массивов и конкатенация ===" << endl;
    int a[] = {1, 3, 5, 7};
    int b[] = {2, 3, 6};
    int c[10];
    mergeSorted(a, 4, b, 3, c);
    cout << "Слияние [1,3,5,7] и [2,3,6]: ";
    for (int i = 0; i < 7; ++i)
    {
        cout << c[i] << (i == 6 ? "" : " ");
    }
    cout << endl;

    int empty[] = {0};
    int c2[10];
    mergeSorted(a, 4, empty, 0, c2);
    cout << "Слияние [1,3,5,7] и пустого массива: ";
    for (int i = 0; i < 4; ++i)
    {
        cout << c2[i] << (i == 3 ? "" : " ");
    }
    cout << endl;

    char d1[10] = "abc";
    bool ok1 = myConcat(d1, 10, "123456");
    cout << "Конкатенация \"abc\" + \"123456\" в буфер 10: "
         << (ok1 ? "выполнена" : "переполнение")
         << ", результат = \"" << d1 << "\"" << endl;

    char d2[8] = "abc";
    bool ok2 = myConcat(d2, 8, "123456");
    cout << "Конкатенация \"abc\" + \"123456\" в буфер 8: "
         << (ok2 ? "выполнена" : "переполнение (буфер не изменён)")
         << ", результат = \"" << d2 << "\"" << endl;
}

// Вариант 11: частота слов.
struct WordCount
{
    char word[64];
    int count;
};

void demoWordFrequency()
{
    cout << "=== Вариант 11: частота слов ===" << endl;
    char line[1024];
    cout << "Введите строку: ";
    cin.getline(line, sizeof(line));

    WordCount table[128];
    int unique = 0;
    const int n = myStrLen(line);
    int i = 0;
    while (i < n)
    {
        while (i < n && isSpaceChar(line[i]))
        {
            ++i;
        }
        if (i >= n)
        {
            break;
        }
        int j = i;
        while (j < n && !isSpaceChar(line[j]))
        {
            ++j;
        }
        int len = j - i;
        if (len > 63)
        {
            len = 63; // защита буфера; слово длиннее 63 байт обрезается
        }
        char word[64];
        for (int k = 0; k < len; ++k)
        {
            word[k] = line[i + k];
        }
        word[len] = '\0';

        int found = -1;
        for (int t = 0; t < unique; ++t)
        {
            if (myStrCmp(table[t].word, word) == 0)
            {
                found = t;
                break;
            }
        }
        if (found >= 0)
        {
            ++table[found].count;
        }
        else
        {
            copyString(table[unique].word, 64, word);
            table[unique].count = 1;
            ++unique;
        }
        i = j;
    }

    cout << "Уникальных слов: " << unique << endl;
    cout << "Слово\t\tКоличество" << endl;
    for (int t = 0; t < unique; ++t)
    {
        cout << table[t].word << "\t\t" << table[t].count << endl;
    }
}

void printMenu()
{
    cout << "\n=== Лабораторная работа №10. Строки. Вариант 11 ===" << endl;
    cout << "1 — Задача 1 (длина, переворот, слова)" << endl;
    cout << "2 — Задача 2 (поиск и замена подстроки)" << endl;
    cout << "3 — Задача 3 (слияние массивов и конкатенация)" << endl;
    cout << "4 — Вариант 11 (частота слов)" << endl;
    cout << "0 — Выход" << endl;
    cout << "Выбор: ";
}

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    int choice = -1;
    while (true)
    {
        printMenu();
        if (!(cin >> choice))
        {
            break;
        }
        cin.ignore(10000, '\n');
        if (choice == 0)
        {
            break;
        }
        switch (choice)
        {
        case 1:
            demoTask1();
            break;
        case 2:
            demoTask2();
            break;
        case 3:
            demoTask3();
            break;
        case 4:
            demoWordFrequency();
            break;
        default:
            cout << "Неверный пункт меню." << endl;
            break;
        }
    }
    cout << "Работа завершена." << endl;
    return 0;
}
