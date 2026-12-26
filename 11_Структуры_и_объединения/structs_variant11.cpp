// Лабораторная работа №11. Структуры и объединения. Вариант 11
// Задача 1: структура «Студент», ввод с проверкой, средний балл, лучший студент.
// Задача 2: исследование sizeof/alignof/offsetof, padding, #pragma pack(1).
// Задача 3: tagged union «значение датчика».
// Вариант 11: tagged union «фигура» (круг, прямоугольник, треугольник),
// площадь, периметр, проверка вписанности в единичный квадрат.
#include <iostream>
#include <string>
#include <iomanip>
#include <cstddef>
#include <climits>
#include <cmath>
#include <clocale>

using namespace std;

// -------------------- Задача 1. Студент --------------------

struct Student
{
    string surname;
    string name;
    int group;
    int marks[3];
};

bool isBlankString(const string& s)
{
    for (size_t i = 0; i < s.size(); ++i)
    {
        if (s[i] != ' ' && s[i] != '\t')
        {
            return false;
        }
    }
    return true;
}

bool isValidGroup(int group)
{
    return group > 0;
}

bool isValidMark(int mark)
{
    return mark >= 1 && mark <= 5;
}

bool validateStudent(const Student& s, string& error)
{
    if (isBlankString(s.surname))
    {
        error = "пустая фамилия";
        return false;
    }
    if (isBlankString(s.name))
    {
        error = "пустое имя";
        return false;
    }
    if (!isValidGroup(s.group))
    {
        error = "номер группы должен быть положительным";
        return false;
    }
    for (int i = 0; i < 3; ++i)
    {
        if (!isValidMark(s.marks[i]))
        {
            error = "оценка вне диапазона 1..5";
            return false;
        }
    }
    return true;
}

int readInt(const char* prompt)
{
    while (true)
    {
        cout << prompt;
        long long value;
        if (cin >> value)
        {
            cin.ignore(10000, '\n');
            if (value < INT_MIN || value > INT_MAX)
            {
                cout << "Ошибка: число вне диапазона int. Повторите ввод." << endl;
                continue;
            }
            return static_cast<int>(value);
        }
        cout << "Ошибка ввода: нужно целое число." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

string readNonEmptyLine(const char* prompt)
{
    string s;
    while (true)
    {
        cout << prompt;
        getline(cin, s);
        if (!isBlankString(s))
        {
            return s;
        }
        cout << "Ошибка: поле не может быть пустым. Повторите ввод." << endl;
    }
}

void readStudent(Student& s)
{
    s.surname = readNonEmptyLine("Фамилия: ");
    s.name = readNonEmptyLine("Имя: ");
    while (true)
    {
        s.group = readInt("Номер группы: ");
        if (isValidGroup(s.group))
        {
            break;
        }
        cout << "Ошибка: номер группы должен быть положительным." << endl;
    }
    for (int i = 0; i < 3; ++i)
    {
        while (true)
        {
            string prompt = "Оценка " + to_string(i + 1) + ": ";
            int mark = readInt(prompt.c_str());
            if (isValidMark(mark))
            {
                s.marks[i] = mark;
                break;
            }
            cout << "Ошибка: оценка должна быть от 1 до 5." << endl;
        }
    }
    string error;
    if (!validateStudent(s, error))
    {
        cout << "Ошибка в данных студента: " << error << endl;
    }
}

double averageMark(const Student& s)
{
    return (s.marks[0] + s.marks[1] + s.marks[2]) / 3.0;
}

int findBestStudent(const Student* students, int n)
{
    int best = 0;
    for (int i = 1; i < n; ++i)
    {
        if (averageMark(students[i]) > averageMark(students[best]))
        {
            best = i;
        }
    }
    return best;
}

void printStudent(const Student& s)
{
    cout << left << setw(15) << s.surname
         << setw(12) << s.name
         << right << setw(6) << s.group << "   "
         << fixed << setprecision(2) << setw(5) << averageMark(s) << "   "
         << s.marks[0] << " " << s.marks[1] << " " << s.marks[2]
         << endl;
}

void printValidation(const char* label, const Student& s)
{
    string error;
    bool ok = validateStudent(s, error);
    cout << label << ": " << (ok ? "принят" : "отклонён");
    if (!ok)
    {
        cout << " (" << error << ")";
    }
    cout << endl;
}

void runValidationTests()
{
    cout << "\nПроверка валидации:" << endl;
    Student ok{"Иванов", "Иван", 101, {5, 4, 5}};
    printValidation("Корректный студент", ok);

    Student emptySurname = ok;
    emptySurname.surname = "";
    printValidation("Пустая фамилия", emptySurname);

    Student negativeGroup = ok;
    negativeGroup.group = -5;
    printValidation("Отрицательный номер группы", negativeGroup);

    Student markZero = ok;
    markZero.marks[1] = 0;
    printValidation("Оценка 0", markZero);

    Student markSix = ok;
    markSix.marks[2] = 6;
    printValidation("Оценка 6", markSix);

    Student partial{};
    cout << "Частичная инициализация Student{}: фамилия пустая = "
         << (partial.surname.empty() ? "да" : "нет")
         << ", группа = " << partial.group
         << ", оценка[0] = " << partial.marks[0] << endl;
}

void demoStudents()
{
    cout << "=== Задача 1: структура «Студент» ===" << endl;
    int n;
    while (true)
    {
        n = readInt("Введите количество студентов N (5-100): ");
        if (n >= 5 && n <= 100)
        {
            break;
        }
        cout << "Ошибка: введите N от 5 до 100." << endl;
    }
    Student* students = new Student[n];
    for (int i = 0; i < n; ++i)
    {
        cout << "\nСтудент " << i + 1 << ":" << endl;
        readStudent(students[i]);
    }
    cout << "\nВведённые студенты:" << endl;
    cout << left << setw(15) << "Фамилия" << setw(12) << "Имя"
         << right << setw(6) << "Группа" << "   " << setw(6) << "Средний"
         << "   Оценки" << endl;
    for (int i = 0; i < n; ++i)
    {
        printStudent(students[i]);
    }
    int best = findBestStudent(students, n);
    cout << "\nЛучший студент: " << students[best].surname << " "
         << students[best].name << ", средний балл "
         << fixed << setprecision(2) << averageMark(students[best]) << endl;

    runValidationTests();
    delete[] students;
}

// -------------------- Задача 2. Раскладка в памяти --------------------

struct LayoutBad
{
    char a;
    int b;
    double c;
    short d;
};

struct LayoutMid
{
    short d;
    char a;
    int b;
    double c;
};

struct LayoutGood
{
    double c;
    int b;
    short d;
    char a;
};

#pragma pack(push, 1)
struct LayoutPacked
{
    char a;
    int b;
    double c;
    short d;
};
#pragma pack(pop)

struct EmptyStruct
{
};

struct OneChar
{
    char c;
};

union ValueUnion
{
    char c;
    int i;
    double d;
    char text[32];
};

void printLayoutRow(const char* name, size_t size, size_t align,
                    size_t oa, size_t ob, size_t oc, size_t od)
{
    cout << left << setw(14) << name
         << right << setw(8) << size
         << setw(9) << align
         << setw(8) << oa << setw(8) << ob
         << setw(8) << oc << setw(8) << od << endl;
}

void demoLayout()
{
    cout << "=== Задача 2: размеры, выравнивание и смещения ===" << endl;
    cout << "Размеры базовых типов: char=" << sizeof(char)
         << ", short=" << sizeof(short)
         << ", int=" << sizeof(int)
         << ", double=" << sizeof(double)
         << ", указатель=" << sizeof(void*) << endl;
    cout << "Выравнивание типов: char=" << alignof(char)
         << ", short=" << alignof(short)
         << ", int=" << alignof(int)
         << ", double=" << alignof(double)
         << ", указатель=" << alignof(void*) << endl;

    cout << "\nСтруктура      sizeof  alignof  offset(a) offset(b) offset(c) offset(d)" << endl;
    printLayoutRow("LayoutBad", sizeof(LayoutBad), alignof(LayoutBad),
                   offsetof(LayoutBad, a), offsetof(LayoutBad, b),
                   offsetof(LayoutBad, c), offsetof(LayoutBad, d));
    printLayoutRow("LayoutMid", sizeof(LayoutMid), alignof(LayoutMid),
                   offsetof(LayoutMid, a), offsetof(LayoutMid, b),
                   offsetof(LayoutMid, c), offsetof(LayoutMid, d));
    printLayoutRow("LayoutGood", sizeof(LayoutGood), alignof(LayoutGood),
                   offsetof(LayoutGood, a), offsetof(LayoutGood, b),
                   offsetof(LayoutGood, c), offsetof(LayoutGood, d));
    printLayoutRow("LayoutPacked", sizeof(LayoutPacked), alignof(LayoutPacked),
                   offsetof(LayoutPacked, a), offsetof(LayoutPacked, b),
                   offsetof(LayoutPacked, c), offsetof(LayoutPacked, d));

    cout << "\nПустая структура: sizeof=" << sizeof(EmptyStruct)
         << ", alignof=" << alignof(EmptyStruct) << endl;
    cout << "Структура из одного char: sizeof=" << sizeof(OneChar)
         << ", alignof=" << alignof(OneChar) << endl;
    cout << "Объединение ValueUnion: sizeof=" << sizeof(ValueUnion)
         << ", alignof=" << alignof(ValueUnion)
         << " (наибольший член text[32])" << endl;

    Student arr[2];
    char* p0 = reinterpret_cast<char*>(&arr[0]);
    char* p1 = reinterpret_cast<char*>(&arr[1]);
    cout << "Разность адресов соседних Student: " << (p1 - p0)
         << " байт, sizeof(Student)=" << sizeof(Student) << endl;

    cout << "\nВыигрыш от оптимального порядка полей: "
         << sizeof(LayoutBad) - sizeof(LayoutGood) << " байт ("
         << sizeof(LayoutGood) << " вместо " << sizeof(LayoutBad) << ")." << endl;
    cout << "Упаковка #pragma pack(1) уменьшает LayoutBad до "
         << sizeof(LayoutPacked) << " байт, но снимает выравнивание." << endl;
}

// -------------------- Задача 3. Tagged union «датчик» --------------------

enum class Tag
{
    NONE,
    INT,
    FLOAT,
    TEXT
};

struct SensorValue
{
    Tag tag = Tag::NONE;
    union
    {
        long long i;
        double f;
        char text[32];
    };
};

void putInt(SensorValue& v, long long x)
{
    v.tag = Tag::INT;
    v.i = x;
}

void putFloat(SensorValue& v, double x)
{
    v.tag = Tag::FLOAT;
    v.f = x;
}

void putText(SensorValue& v, const char* s)
{
    v.tag = Tag::TEXT;
    int i = 0;
    while (i < 31 && s[i] != '\0')
    {
        v.text[i] = s[i];
        ++i;
    }
    v.text[i] = '\0';
}

bool readInt(const SensorValue& v, long long& out)
{
    if (v.tag != Tag::INT)
    {
        return false;
    }
    out = v.i;
    return true;
}

bool readFloat(const SensorValue& v, double& out)
{
    if (v.tag != Tag::FLOAT)
    {
        return false;
    }
    out = v.f;
    return true;
}

bool readText(const SensorValue& v, char out[], int size)
{
    if (v.tag != Tag::TEXT || size <= 0)
    {
        return false;
    }
    int i = 0;
    while (i < size - 1 && v.text[i] != '\0')
    {
        out[i] = v.text[i];
        ++i;
    }
    out[i] = '\0';
    return true;
}

void printValue(const SensorValue& v)
{
    switch (v.tag)
    {
    case Tag::NONE:
        cout << "(пусто)";
        break;
    case Tag::INT:
        cout << v.i;
        break;
    case Tag::FLOAT:
        cout << v.f;
        break;
    case Tag::TEXT:
        cout << v.text;
        break;
    }
}

int textLength(const char* s)
{
    int n = 0;
    while (s[n] != '\0')
    {
        ++n;
    }
    return n;
}

void demoSensor()
{
    cout << "=== Задача 3: tagged union «значение датчика» ===" << endl;
    cout << "sizeof(SensorValue) = " << sizeof(SensorValue) << " байт" << endl;

    SensorValue v;
    cout << "Начальное значение (NONE): ";
    printValue(v);
    cout << endl;

    long long li = 0;
    double lf = 0.0;
    char buf[64];
    cout << "readInt из NONE: "
         << (readInt(v, li) ? "OK" : "ошибка — активен тег NONE") << endl;

    putInt(v, 42);
    cout << "putInt(42): ";
    printValue(v);
    cout << endl;
    if (readInt(v, li))
    {
        cout << "readInt: OK, значение " << li << endl;
    }
    cout << "readFloat после INT: "
         << (readFloat(v, lf) ? "OK" : "ошибка — тег не FLOAT") << endl;

    putFloat(v, 3.14159);
    cout << "putFloat(3.14159): ";
    printValue(v);
    cout << endl;
    if (readFloat(v, lf))
    {
        cout << "readFloat: OK, значение " << fixed << setprecision(5) << lf << endl;
    }
    cout << "readInt после FLOAT: "
         << (readInt(v, li) ? "OK" : "ошибка — тег не INT") << endl;

    putText(v, "temp=25C");
    cout << "putText(\"temp=25C\"): ";
    printValue(v);
    cout << endl;
    if (readText(v, buf, sizeof(buf)))
    {
        cout << "readText: OK, значение \"" << buf << "\"" << endl;
    }
    cout << "readInt после TEXT: "
         << (readInt(v, li) ? "OK" : "ошибка — тег не INT") << endl;

    const char* longText = "0123456789012345678901234567890123456789";
    putText(v, longText);
    cout << "putText длинной строки (40 символов): ";
    printValue(v);
    cout << endl;
    readText(v, buf, sizeof(buf));
    cout << "Длина сохранённого текста: " << textLength(buf)
         << " (буфер text[32] хранит не более 31 символа)" << endl;
}

// -------------------- Вариант 11. Tagged union «фигура» --------------------

enum class FigureType
{
    NONE,
    CIRCLE,
    RECTANGLE,
    TRIANGLE
};

struct Point
{
    double x;
    double y;
};

struct CircleData
{
    double cx;
    double cy;
    double r;
};

struct RectData
{
    double x;
    double y;
    double w;
    double h;
};

struct TriangleData
{
    Point a;
    Point b;
    Point c;
};

struct Figure
{
    FigureType type = FigureType::NONE;
    union
    {
        CircleData circle;
        RectData rect;
        TriangleData tri;
    };
};

const double PI_VALUE = 3.14159265358979323846;
const double EPS = 1e-9;

double distanceBetween(const Point& a, const Point& b)
{
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    return sqrt(dx * dx + dy * dy);
}

double triangleDoubleArea(const TriangleData& t)
{
    return (t.b.x - t.a.x) * (t.c.y - t.a.y) -
           (t.b.y - t.a.y) * (t.c.x - t.a.x);
}

bool validFigure(const Figure& f, string& error)
{
    switch (f.type)
    {
    case FigureType::NONE:
        error = "фигура не задана";
        return false;
    case FigureType::CIRCLE:
        if (f.circle.r <= 0.0)
        {
            error = "радиус должен быть положительным";
            return false;
        }
        return true;
    case FigureType::RECTANGLE:
        if (f.rect.w <= 0.0 || f.rect.h <= 0.0)
        {
            error = "стороны прямоугольника должны быть положительными";
            return false;
        }
        return true;
    case FigureType::TRIANGLE:
        if (distanceBetween(f.tri.a, f.tri.b) <= 0.0 ||
            distanceBetween(f.tri.b, f.tri.c) <= 0.0 ||
            distanceBetween(f.tri.c, f.tri.a) <= 0.0)
        {
            error = "вершины треугольника совпадают";
            return false;
        }
        if (fabs(triangleDoubleArea(f.tri)) < EPS)
        {
            error = "точки лежат на одной прямой";
            return false;
        }
        return true;
    }
    return false;
}

double figureArea(const Figure& f)
{
    switch (f.type)
    {
    case FigureType::CIRCLE:
        return PI_VALUE * f.circle.r * f.circle.r;
    case FigureType::RECTANGLE:
        return f.rect.w * f.rect.h;
    case FigureType::TRIANGLE:
        return fabs(triangleDoubleArea(f.tri)) * 0.5;
    case FigureType::NONE:
        return 0.0;
    }
    return 0.0;
}

double figurePerimeter(const Figure& f)
{
    switch (f.type)
    {
    case FigureType::CIRCLE:
        return 2.0 * PI_VALUE * f.circle.r;
    case FigureType::RECTANGLE:
        return 2.0 * (f.rect.w + f.rect.h);
    case FigureType::TRIANGLE:
        return distanceBetween(f.tri.a, f.tri.b) +
               distanceBetween(f.tri.b, f.tri.c) +
               distanceBetween(f.tri.c, f.tri.a);
    case FigureType::NONE:
        return 0.0;
    }
    return 0.0;
}

bool fitsUnitSquare(const Figure& f)
{
    switch (f.type)
    {
    case FigureType::CIRCLE:
        return f.circle.cx - f.circle.r >= -EPS &&
               f.circle.cx + f.circle.r <= 1.0 + EPS &&
               f.circle.cy - f.circle.r >= -EPS &&
               f.circle.cy + f.circle.r <= 1.0 + EPS;
    case FigureType::RECTANGLE:
        return f.rect.x >= -EPS && f.rect.y >= -EPS &&
               f.rect.x + f.rect.w <= 1.0 + EPS &&
               f.rect.y + f.rect.h <= 1.0 + EPS;
    case FigureType::TRIANGLE:
        return f.tri.a.x >= -EPS && f.tri.a.x <= 1.0 + EPS &&
               f.tri.a.y >= -EPS && f.tri.a.y <= 1.0 + EPS &&
               f.tri.b.x >= -EPS && f.tri.b.x <= 1.0 + EPS &&
               f.tri.b.y >= -EPS && f.tri.b.y <= 1.0 + EPS &&
               f.tri.c.x >= -EPS && f.tri.c.x <= 1.0 + EPS &&
               f.tri.c.y >= -EPS && f.tri.c.y <= 1.0 + EPS;
    case FigureType::NONE:
        return false;
    }
    return false;
}

void printFigure(const char* name, const Figure& f)
{
    string error;
    cout << name << ": ";
    if (!validFigure(f, error))
    {
        cout << "некорректная фигура (" << error << ")" << endl;
        return;
    }
    cout << "площадь = " << fixed << setprecision(4) << figureArea(f)
         << ", периметр = " << figurePerimeter(f)
         << ", вписана в единичный квадрат: "
         << (fitsUnitSquare(f) ? "да" : "нет") << endl;
}

void makeCircle(Figure& f, double cx, double cy, double r)
{
    f.type = FigureType::CIRCLE;
    f.circle.cx = cx;
    f.circle.cy = cy;
    f.circle.r = r;
}

void makeRect(Figure& f, double x, double y, double w, double h)
{
    f.type = FigureType::RECTANGLE;
    f.rect.x = x;
    f.rect.y = y;
    f.rect.w = w;
    f.rect.h = h;
}

void makeTriangle(Figure& f, double x1, double y1, double x2, double y2,
                  double x3, double y3)
{
    f.type = FigureType::TRIANGLE;
    f.tri.a = {x1, y1};
    f.tri.b = {x2, y2};
    f.tri.c = {x3, y3};
}

void demoFigures()
{
    cout << "=== Вариант 11: tagged union «фигура» ===" << endl;
    Figure f;

    makeCircle(f, 0.5, 0.5, 0.4);
    printFigure("Круг (0.5; 0.5), R = 0.4", f);

    makeRect(f, 0.1, 0.2, 0.7, 0.6);
    printFigure("Прямоугольник (0.1; 0.2), 0.7 x 0.6", f);

    makeRect(f, 0.5, 0.5, 0.7, 0.2);
    printFigure("Прямоугольник (0.5; 0.5), 0.7 x 0.2", f);

    makeTriangle(f, 0.1, 0.1, 0.9, 0.1, 0.5, 0.8);
    printFigure("Треугольник (0.1;0.1), (0.9;0.1), (0.5;0.8)", f);

    makeTriangle(f, 0.2, 0.2, 1.2, 0.2, 0.2, 0.6);
    printFigure("Треугольник (0.2;0.2), (1.2;0.2), (0.2;0.6)", f);

    makeTriangle(f, 0.0, 0.0, 1.0, 0.0, 2.0, 0.0);
    printFigure("Вырожденный треугольник (0;0), (1;0), (2;0)", f);

    makeCircle(f, 0.5, 0.5, 0.0);
    printFigure("Круг с радиусом 0", f);

    Figure none;
    printFigure("Фигура с тегом NONE", none);
}

void printMenu()
{
    cout << "\n=== Лабораторная работа №11. Структуры и объединения. Вариант 11 ===" << endl;
    cout << "1 — Задача 1 (структура «Студент»)" << endl;
    cout << "2 — Задача 2 (размеры, выравнивание, смещения)" << endl;
    cout << "3 — Задача 3 (tagged union «датчик»)" << endl;
    cout << "4 — Вариант 11 (tagged union «фигура»)" << endl;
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
            demoStudents();
            break;
        case 2:
            demoLayout();
            break;
        case 3:
            demoSensor();
            break;
        case 4:
            demoFigures();
            break;
        default:
            cout << "Неверный пункт меню." << endl;
            break;
        }
    }
    cout << "Работа завершена." << endl;
    return 0;
}
