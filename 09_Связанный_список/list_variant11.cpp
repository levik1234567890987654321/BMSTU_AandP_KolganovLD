// Лабораторная работа №9. Односвязный список. Вариант 11
// Задача 3.1: базовые операции над списком.
// Задача 3.2: удаление дубликатов (оставить первое вхождение).
// Задача 3.3: сравнение времени вставки в начало массива и списка.
// Задача 3.4*: сортировка списка вставками.
// Задача 3.5*: рекурсивные длина и вывод в обратном порядке.
// Вариант 11: поиск минимума и максимума за один проход.
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <clocale>

using namespace std;

struct Node
{
    int data;
    Node* next;
};

// Вставка в начало списка.
void pushFront(Node*& head, int value)
{
    head = new Node{value, head};
}

// Вставка в конец списка.
void pushBack(Node*& head, int value)
{
    Node* node = new Node{value, nullptr};
    if (head == nullptr)
    {
        head = node;
        return;
    }
    Node* cur = head;
    while (cur->next != nullptr)
    {
        cur = cur->next;
    }
    cur->next = node;
}

// Вставка по позиции: pos = 0 — в начало, pos = длина — в конец.
bool insertAt(Node*& head, int pos, int value)
{
    if (pos < 0)
    {
        return false;
    }
    if (pos == 0)
    {
        pushFront(head, value);
        return true;
    }
    Node* prev = head;
    int index = 0;
    while (prev != nullptr && index < pos - 1)
    {
        prev = prev->next;
        ++index;
    }
    if (prev == nullptr)
    {
        return false;
    }
    Node* node = new Node{value, prev->next};
    prev->next = node;
    return true;
}

// Поиск первого узла со значением value.
Node* findValue(Node* head, int value)
{
    for (Node* cur = head; cur != nullptr; cur = cur->next)
    {
        if (cur->data == value)
        {
            return cur;
        }
    }
    return nullptr;
}

// Удаление первого вхождения value.
bool removeValue(Node*& head, int value)
{
    if (head == nullptr)
    {
        return false;
    }
    if (head->data == value)
    {
        Node* victim = head;
        head = head->next;
        delete victim;
        return true;
    }
    Node* prev = head;
    while (prev->next != nullptr && prev->next->data != value)
    {
        prev = prev->next;
    }
    if (prev->next == nullptr)
    {
        return false;
    }
    Node* victim = prev->next;
    prev->next = victim->next;
    delete victim;
    return true;
}

// Вывод списка в одну строку.
void printList(const Node* head)
{
    if (head == nullptr)
    {
        cout << "(пустой список)" << endl;
        return;
    }
    for (const Node* cur = head; cur != nullptr; cur = cur->next)
    {
        cout << cur->data;
        if (cur->next != nullptr)
        {
            cout << " -> ";
        }
    }
    cout << endl;
}

// Подсчёт длины списка.
int listLength(const Node* head)
{
    int count = 0;
    for (const Node* cur = head; cur != nullptr; cur = cur->next)
    {
        ++count;
    }
    return count;
}

// Очистка списка с освобождением памяти.
void clearList(Node*& head)
{
    while (head != nullptr)
    {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

// Вариант 11: минимум и максимум за один проход.
bool minMaxValue(const Node* head, int& minValue, int& maxValue)
{
    if (head == nullptr)
    {
        return false;
    }
    minValue = head->data;
    maxValue = head->data;
    for (const Node* cur = head->next; cur != nullptr; cur = cur->next)
    {
        if (cur->data < minValue)
        {
            minValue = cur->data;
        }
        if (cur->data > maxValue)
        {
            maxValue = cur->data;
        }
    }
    return true;
}

// Задача 3.2: удаление всех дубликатов, кроме первого вхождения.
int removeDuplicates(Node*& head)
{
    int removed = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next)
    {
        Node* prev = cur;
        while (prev->next != nullptr)
        {
            if (prev->next->data == cur->data)
            {
                Node* victim = prev->next;
                prev->next = victim->next;
                delete victim;
                ++removed;
            }
            else
            {
                prev = prev->next;
            }
        }
    }
    return removed;
}

// Вставка узла в уже упорядоченный список (для сортировки вставками).
void sortedInsert(Node*& sorted, Node* node)
{
    node->next = nullptr;
    if (sorted == nullptr || node->data < sorted->data)
    {
        node->next = sorted;
        sorted = node;
        return;
    }
    Node* cur = sorted;
    while (cur->next != nullptr && cur->next->data <= node->data)
    {
        cur = cur->next;
    }
    node->next = cur->next;
    cur->next = node;
}

// Задача 3.4*: сортировка списка вставками переносом узлов.
void insertionSortList(Node*& head)
{
    Node* sorted = nullptr;
    Node* cur = head;
    while (cur != nullptr)
    {
        Node* next = cur->next;
        sortedInsert(sorted, cur);
        cur = next;
    }
    head = sorted;
}

// Задача 3.5*: рекурсивная длина.
int lengthRecursive(const Node* head)
{
    if (head == nullptr)
    {
        return 0;
    }
    return 1 + lengthRecursive(head->next);
}

// Задача 3.5*: рекурсивный вывод в обратном порядке.
void printReverse(const Node* head)
{
    if (head == nullptr)
    {
        return;
    }
    printReverse(head->next);
    cout << head->data << " ";
}

// Задача 3.3: экспериментальное сравнение вставки в начало.
void demoFrontInsertTiming()
{
    const int N = 10000;
    int* values = new int[N];
    srand(12345);
    for (int i = 0; i < N; ++i)
    {
        values[i] = rand() % 2001 - 1000;
    }

    int* array = new int[N];
    int size = 0;
    auto startArray = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i)
    {
        for (int j = size; j > 0; --j)
        {
            array[j] = array[j - 1];
        }
        array[0] = values[i];
        ++size;
    }
    auto finishArray = chrono::high_resolution_clock::now();

    Node* head = nullptr;
    auto startList = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i)
    {
        pushFront(head, values[i]);
    }
    auto finishList = chrono::high_resolution_clock::now();

    double arrayMs = chrono::duration<double, milli>(finishArray - startArray).count();
    double listMs = chrono::duration<double, milli>(finishList - startList).count();
    cout << fixed << setprecision(3);
    cout << "Количество элементов: " << N << endl;
    cout << "Вставка в начало массива (со сдвигом): " << arrayMs << " мс" << endl;
    cout << "Вставка в начало списка: " << listMs << " мс" << endl;
    if (listMs > 0.0)
    {
        cout << "Массив медленнее списка в " << arrayMs / listMs << " раз" << endl;
    }
    cout << "Проверка: первый элемент списка " << head->data
         << ", первый элемент массива " << array[0] << endl;

    clearList(head);
    delete[] array;
    delete[] values;
}

// Задача 3.1 + вариант 11: демонстрация операций и краевых случаев.
void demoBasicOperations()
{
    cout << "=== Задача 3.1: операции над списком ===" << endl;
    Node* head = nullptr;
    int minValue = 0, maxValue = 0;

    cout << "Пустой список: ";
    printList(head);
    cout << "Длина пустого списка: " << listLength(head) << endl;
    cout << "Поиск 5 в пустом списке: "
         << (findValue(head, 5) != nullptr ? "найден" : "не найден") << endl;
    cout << "Удаление 5 из пустого списка: "
         << (removeValue(head, 5) ? "выполнено" : "значение не найдено") << endl;
    cout << "Минимум/максимум пустого списка: "
         << (minMaxValue(head, minValue, maxValue) ? "найдены" : "список пуст") << endl;

    pushFront(head, 3);
    cout << "pushFront(3) в пустой список: ";
    printList(head);

    pushBack(head, 7);
    cout << "pushBack(7): ";
    printList(head);

    insertAt(head, 1, 5);
    cout << "insertAt(1, 5): ";
    printList(head);

    insertAt(head, 0, 1);
    cout << "insertAt(0, 1): ";
    printList(head);

    insertAt(head, 4, 9);
    cout << "insertAt(4, 9): ";
    printList(head);

    cout << "insertAt(99, 10): "
         << (insertAt(head, 99, 10) ? "добавлен" : "позиция вне диапазона, список не изменён")
         << endl;
    cout << "Поиск 5: " << (findValue(head, 5) != nullptr ? "найден" : "не найден")
         << ", поиск 100: " << (findValue(head, 100) != nullptr ? "найден" : "не найден")
         << endl;

    removeValue(head, 3);
    cout << "removeValue(3): ";
    printList(head);

    removeValue(head, 1);
    cout << "removeValue(1) — удаление головы: ";
    printList(head);

    removeValue(head, 9);
    cout << "removeValue(9) — удаление последнего: ";
    printList(head);

    cout << "removeValue(42): "
         << (removeValue(head, 42) ? "выполнено" : "значение не найдено, список не изменён")
         << endl;
    cout << "Длина текущего списка: " << listLength(head) << endl;
    clearList(head);

    cout << "\n=== Вариант 11: минимум и максимум за один проход ===" << endl;
    const int values[] = {-4, 12, 0, -9, 12, 7};
    for (int i = 0; i < 6; ++i)
    {
        pushBack(head, values[i]);
    }
    cout << "Список: ";
    printList(head);
    if (minMaxValue(head, minValue, maxValue))
    {
        cout << "Минимум: " << minValue << ", максимум: " << maxValue << endl;
    }

    clearList(head);
    pushBack(head, 42);
    cout << "Список из одного элемента: ";
    printList(head);
    minMaxValue(head, minValue, maxValue);
    cout << "Минимум: " << minValue << ", максимум: " << maxValue << endl;
    clearList(head);
}

// Задача 3.2: ввод чисел до 0 и удаление дубликатов.
void demoRemoveDuplicates()
{
    cout << "=== Задача 3.2: удаление дубликатов ===" << endl;
    Node* head = nullptr;
    int x;
    cout << "Введите целые числа (0 — конец ввода): ";
    while (cin >> x && x != 0)
    {
        pushBack(head, x);
    }
    cin.clear();
    cin.ignore(10000, '\n');

    cout << "Исходный список: ";
    printList(head);
    int removed = removeDuplicates(head);
    cout << "Удалено дубликатов: " << removed << endl;
    cout << "Список после удаления дубликатов: ";
    printList(head);

    int minValue, maxValue;
    if (minMaxValue(head, minValue, maxValue))
    {
        cout << "Минимум: " << minValue << ", максимум: " << maxValue << endl;
    }
    clearList(head);
}

// Задача 3.4*: сортировка вставками.
void demoSort()
{
    cout << "=== Задача 3.4*: сортировка списка вставками ===" << endl;
    Node* head = nullptr;
    int x;
    cout << "Введите целые числа (0 — конец ввода): ";
    while (cin >> x && x != 0)
    {
        pushBack(head, x);
    }
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "До сортировки: ";
    printList(head);
    insertionSortList(head);
    cout << "После сортировки: ";
    printList(head);
    clearList(head);
}

// Задача 3.5*: рекурсивные функции.
void demoRecursive()
{
    cout << "=== Задача 3.5*: рекурсивные операции ===" << endl;
    Node* head = nullptr;
    int x;
    cout << "Введите целые числа (0 — конец ввода): ";
    while (cin >> x && x != 0)
    {
        pushFront(head, x);
    }
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Список: ";
    printList(head);
    cout << "Длина (итеративно): " << listLength(head) << endl;
    cout << "Длина (рекурсивно): " << lengthRecursive(head) << endl;
    cout << "Обратный порядок (рекурсивно): ";
    printReverse(head);
    cout << endl;
    clearList(head);
}

void printMenu()
{
    cout << "\n=== Лабораторная работа №9. Вариант 11 ===" << endl;
    cout << "1 — Задача 3.1 и вариант 11 (операции, минимум и максимум)" << endl;
    cout << "2 — Задача 3.2 (удаление дубликатов)" << endl;
    cout << "3 — Задача 3.3 (время вставки: массив и список)" << endl;
    cout << "4 — Задача 3.4* (сортировка вставками)" << endl;
    cout << "5 — Задача 3.5* (рекурсивные длина и обратный вывод)" << endl;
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
            demoBasicOperations();
            break;
        case 2:
            demoRemoveDuplicates();
            break;
        case 3:
            demoFrontInsertTiming();
            break;
        case 4:
            demoSort();
            break;
        case 5:
            demoRecursive();
            break;
        default:
            cout << "Неверный пункт меню." << endl;
            break;
        }
    }
    cout << "Работа завершена." << endl;
    return 0;
}
