#include <iostream>
#include <windows.h>
using namespace std;

// =============== ОДНОСВЯЗНЫЙ СПИСОК ===============

struct Node // Создание узла
{
    int data;
    Node* next;

    Node(int value)
    {
        data = value;
        next = nullptr;
    }
};

struct List // Создание однонаправленного списка
{
    Node* head;

    List() { head = nullptr; }
    ~List() { clear(); }

    void print();                                // Вывод в консоль
    void pushFront(int value);                   // Вставка в начало
    void pushBack(int value);                    // Вставка в конец
    void insertInd(int ind, int value);          // Вставка по индексу    
    void insertAfter(int ind, int value);        // Вставка после индекса
    void insertBefore(int ind, int value);       // Вставка перед индексом
    void insertBeforeVal(int target, int value); // Вставка перед значением
    void insertAfterVal(int target, int value);  // Вставка после значения
    void insertKIND(int ind, int k);             // Вставка K элементов 
    void deleteKIND(int ind, int k);             // Удаление K элементов
    void sort();                                 // Сортировка
    void clear();                                // Удаление списка
};

void List::print() // Вывод в консоль
{
    Node* current = head;
    if (head == nullptr)
    {
        cout << "Список пуст" << endl;
        return;
    }
    while (current != nullptr)
    {
        cout << current->data << ' ';
        current = current->next;
    }
    cout << endl;
}

void List::pushFront(int value)  // Вставка в начало
{
    Node* newNode = new Node(value);
    newNode->next = head;
    head = newNode;
}

void List::pushBack(int value)  // Вставка в конец
{
    Node* newNode = new Node(value);
    if (head == nullptr)
    {
        head = newNode;
        return;
    }
    Node* current = head;
    while (current->next != nullptr)
        current = current->next;
    current->next = newNode;
}

void List::insertInd(int ind, int value) // Вставка по индексу
{
    if (ind < 0) return;
    if (ind == 0)
    {
        pushFront(value);
        return;
    }
    Node* current = head;
    for (int i = 0; i < ind - 1 && current != nullptr; i++)
        current = current->next;
    if (current == nullptr) return;

    Node* newNode = new Node(value);
    newNode->next = current->next;
    current->next = newNode;
}

void List::insertAfter(int ind, int value) // Вставка после индекса
{
    if (ind < 0) return;
    Node* current = head;
    for (int i = 0; i < ind && current != nullptr; i++)
        current = current->next;
    if (current == nullptr) return;

    Node* newNode = new Node(value);
    newNode->next = current->next;
    current->next = newNode;
}

void List::insertBefore(int ind, int value) // Вставка перед индексом
{
    if (ind < 0 || head == nullptr) return;
    insertInd(ind, value);
}
void List::insertBeforeVal(int target, int value) // Вставка перед элементом с заданным значением
{
    if (head == nullptr) return;
    if (head->data == target)
    {
        pushFront(value);
        return;
    }
    Node* current = head;
    while (current->next != nullptr && current->next->data != target)
        current = current->next;

    if (current->next == nullptr) return; // Значение не найдено

    Node* newNode = new Node(value);
    newNode->next = current->next;
    current->next = newNode;
}

void List::insertAfterVal(int target, int value) // Вставка после элемента с заданным значением
{
    Node* current = head;
    while (current != nullptr && current->data != target)
        current = current->next;

    if (current == nullptr) return; // Значение не найдено

    Node* newNode = new Node(value);
    newNode->next = current->next;
    current->next = newNode;
}

void List::insertKIND(int ind, int k) // Вставка K элементов
{
    if (ind < 0 || k <= 0) return;

    if (head == nullptr)
    {
        if (ind != 0) return;
        for (int i = 0; i < k; i++)
        {
            int value;
            cout << "Введите элемент " << i + 1 << ": ";
            cin >> value;
            pushBack(value);
        }
        return;
    }
    Node* current = head;
    for (int i = 0; i < ind && current != nullptr; i++)
        current = current->next;
    if (current == nullptr) return;

    for (int i = 0; i < k; i++)
    {
        int value;
        cout << "Введите элемент " << i + 1 << ": ";
        cin >> value;
        insertAfter(ind, value);
        ind++;
    }
}

void List::deleteKIND(int ind, int k) // Удаление K элементов
{
    if (ind < 0 || k <= 0) return;

    if (ind == 0)
    {
        for (int i = 0; i < k && head != nullptr; i++)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        return;
    }

    Node* current = head;
    for (int i = 0; i < ind - 1 && current != nullptr; i++)
        current = current->next;
    if (current == nullptr) return;

    for (int i = 0; i < k && current->next != nullptr; i++)
    {
        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
    }
}

void List::sort() // Сортировка вставками с пошаговым выводом
{
    if (head == nullptr || head->next == nullptr) return;

    Node* sorted = nullptr;
    Node* current = head;
    int step = 1;

    while (current != nullptr)
    {
        Node* next = current->next;

        if (sorted == nullptr || sorted->data >= current->data)
        {
            current->next = sorted;
            sorted = current;
        }
        else
        {
            Node* temp = sorted;
            while (temp->next != nullptr && temp->next->data < current->data)
                temp = temp->next;

            current->next = temp->next;
            temp->next = current;
        }

        cout << "Шаг " << step++ << " (отсортированная часть): ";
        for (Node* t = sorted; t != nullptr; t = t->next)
            cout << t->data << ' ';
        cout << endl;

        current = next;
    }
    head = sorted;
}



void List::clear() // Удаление списка
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

// =============== ДВУСВЯЗНЫЙ СПИСОК ===============

struct Node2 // Создание узла
{
    int data;
    Node2* next;
    Node2* prev;

    Node2(int value)
    {
        data = value;
        next = nullptr;
        prev = nullptr;
    }
};

struct List2 // Создание двунаправленного списка
{
    Node2* head;
    Node2* tail;

    List2()
    {
        head = nullptr;
        tail = nullptr;
    }

    ~List2() { clear2(); }

    void print2();                                // Вывод в консоль
    void pushFront2(int value);                   // Вставка в начало
    void pushBack2(int value);                    // Вставка в конец
    void insertInd2(int ind, int value);          // Вставка по индексу
    void insertAfter2(int ind, int value);        // Вставка после индекса
    void insertBefore2(int ind, int value);       // Вставка перед индексом
    void insertBeforeVal2(int target, int value); // Вставка перед значением
    void insertAfterVal2(int target, int value);  // Вставка после значения
    void insertKIND2(int ind, int k);             // Вставка K элементов
    void deleteKIND2(int ind, int k);             // Удаление K элементов
    void sort2();                                 // Сортировка списка
    void clear2();                                // Удаление списка    
};

void List2::print2() // Вывод в консоль
{
    Node2* current = head;
    if (head == nullptr)
    {
        cout << "Список пуст" << endl;
        return;
    }
    while (current != nullptr)
    {
        cout << current->data << ' ';
        current = current->next;
    }
    cout << endl;
}

void List2::pushFront2(int value)  // Вставка в начало     
{
    Node2* newNode = new Node2(value);
    if (head == nullptr)
    {
        head = tail = newNode;
        return;
    }
    newNode->next = head;
    head->prev = newNode;
    head = newNode;
}

void List2::pushBack2(int value) // Вставка в конец  
{
    Node2* newNode = new Node2(value);
    if (tail == nullptr)
    {
        head = tail = newNode;
        return;
    }
    newNode->prev = tail;
    tail->next = newNode;
    tail = newNode;
}

void List2::insertInd2(int ind, int value) // Вставка по индексу  
{
    if (ind < 0) return;
    if (ind == 0)
    {
        pushFront2(value);
        return;
    }

    Node2* current = head;
    int i = 0;
    for (i = 0; i < ind && current != nullptr; i++)
        current = current->next;

    if (i != ind) return;
    if (current == nullptr)
    {
        pushBack2(value);
        return;
    }
    Node2* newNode = new Node2(value);
    newNode->next = current;
    newNode->prev = current->prev;
    current->prev->next = newNode;
    current->prev = newNode;
}

void List2::insertAfter2(int ind, int value) // Вставка после индекса  
{
    if (ind < 0) return;
    Node2* current = head;
    for (int i = 0; i < ind && current != nullptr; i++)
        current = current->next;
    if (current == nullptr) return;

    Node2* newNode = new Node2(value);
    newNode->next = current->next;
    newNode->prev = current;

    if (current->next != nullptr)
        current->next->prev = newNode;
    else
        tail = newNode;

    current->next = newNode;
}

void List2::insertBefore2(int ind, int value) // Вставка перед индексом  
{
    if (ind < 0 || head == nullptr) return;
    insertInd2(ind, value);
}
void List2::insertBeforeVal2(int target, int value) // Вставка перед элементом с заданным значением
{
    if (head == nullptr) return;
    if (head->data == target)
    {
        pushFront2(value);
        return;
    }
    Node2* current = head;
    while (current != nullptr && current->data != target)
        current = current->next;

    if (current == nullptr) return; // Значение не найдено

    Node2* newNode = new Node2(value);
    newNode->next = current;
    newNode->prev = current->prev;
    current->prev->next = newNode;
    current->prev = newNode;
}

void List2::insertAfterVal2(int target, int value) // Вставка после элемента с заданным значением
{
    Node2* current = head;
    while (current != nullptr && current->data != target)
        current = current->next;

    if (current == nullptr) return; // Значение не найдено

    Node2* newNode = new Node2(value);
    newNode->next = current->next;
    newNode->prev = current;

    if (current->next != nullptr)
        current->next->prev = newNode;
    else
        tail = newNode;

    current->next = newNode;
}


void List2::insertKIND2(int ind, int k) // Вставка K элементов 
{
    if (ind < 0 || k <= 0) return;

    if (head == nullptr)
    {
        if (ind != 0) return;
        for (int i = 0; i < k; i++)
        {
            int value;
            cout << "Введите элемент " << i + 1 << ": ";
            cin >> value;
            pushBack2(value);
        }
        return;
    }

    Node2* current = head;
    for (int i = 0; i < ind && current != nullptr; i++)
        current = current->next;
    if (current == nullptr) return;

    for (int i = 0; i < k; i++)
    {
        int value;
        cout << "Введите элемент " << i + 1 << ": ";
        cin >> value;

        Node2* newNode = new Node2(value);
        newNode->next = current->next;
        newNode->prev = current;

        if (current->next != nullptr)
            current->next->prev = newNode;
        else
            tail = newNode;

        current->next = newNode;
        current = newNode;
    }
}

void List2::deleteKIND2(int ind, int k) // Удаление К элементов
{
    if (ind < 0 || k <= 0) return;

    Node2* current = head;
    for (int i = 0; i < ind && current != nullptr; i++)
        current = current->next;
    if (current == nullptr) return;

    for (int i = 0; i < k && current != nullptr; i++)
    {
        Node2* temp = current;
        current = current->next;

        if (temp->prev != nullptr)
            temp->prev->next = temp->next;
        else
            head = temp->next;

        if (temp->next != nullptr)
            temp->next->prev = temp->prev;
        else
            tail = temp->prev;

        delete temp;
    }
}

void List2::sort2() // Сортировка вставками с пошаговым выводом
{
    if (head == nullptr || head->next == nullptr) return;

    Node2* sorted = nullptr;
    Node2* current = head;
    int step = 1;

    while (current != nullptr)
    {
        Node2* next = current->next;
        current->prev = current->next = nullptr;

        if (sorted == nullptr || sorted->data >= current->data)
        {
            current->next = sorted;
            if (sorted != nullptr) sorted->prev = current;
            sorted = current;
        }
        else
        {
            Node2* temp = sorted;
            while (temp->next != nullptr && temp->next->data < current->data)
                temp = temp->next;

            current->next = temp->next;
            if (temp->next != nullptr)
                temp->next->prev = current;
            temp->next = current;
            current->prev = temp;
        }

        cout << "Шаг " << step++ << " (отсортированная часть): ";
        for (Node2* t = sorted; t != nullptr; t = t->next)
            cout << t->data << ' ';
        cout << endl;

        current = next;
    }

    head = sorted;
    tail = head;
    while (tail != nullptr && tail->next != nullptr)
        tail = tail->next;
}



void List2::clear2() // Удаление списка
{
    while (head != nullptr)
    {
        Node2* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}



int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    List mylist;
    int n, value, ind, k, target;

    cout << "\n===== ОДНОСВЯЗНЫЙ СПИСОК =====\n";
    cout << "Количество элементов: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Элемент " << i + 1 << ": ";
        cin >> value;
        mylist.pushBack(value);
    }

    cout << "Исходный список: ";
    mylist.print();

    cout << "\nДобавление в начало: ";
    cin >> value;
    mylist.pushFront(value);
    mylist.print();

    cout << "\nДобавление в конец: ";
    cin >> value;
    mylist.pushBack(value);
    mylist.print();

    cout << "\nВставка по индексу. Индекс и значение: ";
    cin >> ind >> value;
    mylist.insertInd(ind, value);
    mylist.print();

    cout << "\nВставка перед индексом. Индекс и значение: ";
    cin >> ind >> value;
    mylist.insertBefore(ind, value);
    mylist.print();

    cout << "\nВставка после индекса. Индекс и значение: ";
    cin >> ind >> value;
    mylist.insertAfter(ind, value);
    mylist.print();

    cout << "\nВставка перед значением. Значение элемента и новое значение: ";
    cin >> target >> value;
    mylist.insertBeforeVal(target, value);
    mylist.print();

    cout << "\nВставка после значения. Значение элемента и новое значение: ";
    cin >> target >> value;
    mylist.insertAfterVal(target, value);
    mylist.print();


    cout << "\nДобавление K элементов. Индекс и K: ";
    cin >> ind >> k;
    mylist.insertKIND(ind, k);
    mylist.print();

    cout << "\nУдаление K элементов. Индекс и K: ";
    cin >> ind >> k;
    mylist.deleteKIND(ind, k);
    mylist.print();

    cout << "\nСортировка:\n";
    mylist.sort();
    mylist.print();

    mylist.clear();
    cout << "После очистки: ";
    mylist.print();
    /////////////////////////////////////////
    ////////////////////////////////////////
    cout << "\n===== ДВУСВЯЗНЫЙ СПИСОК =====\n";
    cout << "Количество элементов: ";
    cin >> n;
    List2 mylist2;


    for (int i = 0; i < n; i++)
    {
        cout << "Элемент " << i + 1 << ": ";
        cin >> value;
        mylist2.pushBack2(value);
    }

    cout << "Исходный список: ";
    mylist2.print2();

    cout << "\nДобавление в начало: ";
    cin >> value;
    mylist2.pushFront2(value);
    mylist2.print2();

    cout << "\nДобавление в конец: ";
    cin >> value;
    mylist2.pushBack2(value);
    mylist2.print2();

    cout << "\nВставка по индексу. Индекс и значение: ";
    cin >> ind >> value;
    mylist2.insertInd2(ind, value);
    mylist2.print2();

    cout << "\nВставка перед индексом. Индекс и значение: ";
    cin >> ind >> value;
    mylist2.insertBefore2(ind, value);
    mylist2.print2();

    cout << "\nВставка после индекса. Индекс и значение: ";
    cin >> ind >> value;
    mylist2.insertAfter2(ind, value);
    mylist2.print2();

    cout << "\nВставка перед значением. Значение элемента и новое значение: ";
    cin >> target >> value;
    mylist2.insertBeforeVal2(target, value);
    mylist2.print2();

    cout << "\nВставка после значения. Значение элемента и новое значение: ";
    cin >> target >> value;
    mylist2.insertAfterVal2(target, value);
    mylist2.print2();

    cout << "\nДобавление K элементов. Индекс и K: ";
    cin >> ind >> k;
    mylist2.insertKIND2(ind, k);
    mylist2.print2();

    cout << "\nУдаление K элементов. Индекс и K: ";
    cin >> ind >> k;
    mylist2.deleteKIND2(ind, k);
    mylist2.print2();

    cout << "\nСортировка:\n";
    mylist2.sort2();
    mylist2.print2();

    mylist2.clear2();
    cout << "После очистки: ";
    mylist2.print2();

    return 0;
}
