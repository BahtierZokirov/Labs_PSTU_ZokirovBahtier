#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <windows.h>

using namespace std;

// Узел двусвязного списка
struct Node
{
    char* key;    // Ключевое поле (строка символов)
    Node* next;
    Node* prev;

    Node(const char* str)
    {
        // Выделяем память под строку (+1 для символа конца строки '\0')
        key = new char[strlen(str) + 1];
        strcpy(key, str);
        next = nullptr;
        prev = nullptr;
    }

    ~Node()
    {
        delete[] key; // Обязательно освобождаем память из-под строки
    }
};

// Двунаправленный список
struct List2
{
    Node* head;
    Node* tail;

    List2()
    {
        head = nullptr;
        tail = nullptr;
    }

    ~List2() { clear(); }

    void print();                                      // Вывод списка
    void pushBack(const char* str);                    // Добавление в конец (для формирования)
    void deleteByKey(const char* targetKey);           // Удаление элемента с заданным ключом
    void insertKBeforeKey(const char* targetKey, int k); // Добавление K элементов перед ключом
    void clear();                                      // Очистка всего списка
};

// Вывод в консоль
void List2::print()
{
    if (head == nullptr)
    {
        cout << "Список пуст!" << endl;
        return;
    }
    Node* current = head;
    while (current != nullptr)
    {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}

// Добавление в конец списка
void List2::pushBack(const char* str)
{
    Node* newNode = new Node(str);
    if (tail == nullptr)
    {
        head = tail = newNode;
        return;
    }
    newNode->prev = tail;
    tail->next = newNode;
    tail = newNode;
}

// Удаление первого найденного элемента с заданным ключом
void List2::deleteByKey(const char* targetKey)
{
    Node* current = head;

    // Ищем узел с нужным ключом (strcmp возвращает 0, если строки равны)
    while (current != nullptr && strcmp(current->key, targetKey) != 0)
        current = current->next;

    if (current == nullptr)
    {
        cout << "Элемент с ключом \"" << targetKey << "\" не найден." << endl;
        return;
    }

    // Перенаправляем указатели соседей
    if (current->prev != nullptr)
        current->prev->next = current->next;
    else
        head = current->next; // Если удаляем первый элемент

    if (current->next != nullptr)
        current->next->prev = current->prev;
    else
        tail = current->prev; // Если удаляем последний элемент

    delete current; // Вызовет деструктор ~Node() и очистит память строки
}

// Добавление K элементов перед элементом с заданным ключом
void List2::insertKBeforeKey(const char* targetKey, int k)
{
    if (k <= 0 || head == nullptr) return;

    Node* current = head;

    // Ищем элемент с заданным ключом
    while (current != nullptr && strcmp(current->key, targetKey) != 0)
        current = current->next;

    if (current == nullptr)
    {
        cout << "Элемент с ключом \"" << targetKey << "\" не найден." << endl;
        return;
    }

    char buffer[256]; // Временный буфер для ввода с клавиатуры

    for (int i = 0; i < k; i++)
    {
        cout << "Введите строку " << i + 1 << ": ";
        cin >> buffer;

        Node* newNode = new Node(buffer);

        // Встраиваем newNode строго перед current
        newNode->next = current;
        newNode->prev = current->prev;

        if (current->prev != nullptr)
            current->prev->next = newNode;
        else
            head = newNode; // Если вставляем перед самым первым элементом

        current->prev = newNode;
    }
}

// Полная очистка списка
void List2::clear()
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    List2 mylist;
    int n, k;
    char buffer[256];

    cout << "===== ФОРМИРОВАНИЕ ДВУСВЯЗНОГО СПИСКА =====" << endl;
    cout << "Введите количество элементов: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Элемент " << i + 1 << ": ";
        cin >> buffer;
        mylist.pushBack(buffer);
    }

    cout << "\nСформированный список: ";
    mylist.print();

    cout << "\n===== УДАЛЕНИЕ ПО КЛЮЧУ =====" << endl;
    cout << "Введите ключ элемента для удаления: ";
    cin >> buffer;
    mylist.deleteByKey(buffer);
    cout << "Список после удаления: ";
    mylist.print();

    cout << "\n===== ДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ ПЕРЕД КЛЮЧОМ =====" << endl;
    cout << "Введите ключ, перед которым нужно вставить: ";
    cin >> buffer;
    cout << "Введите количество элементов K: ";
    cin >> k;
    mylist.insertKBeforeKey(buffer, k);
    cout << "Список после вставки: ";
    mylist.print();

    mylist.clear();
    cout << "\nПосле очистки памяти: ";
    mylist.print();

    return 0;
}
