
#include <iostream>
#include <windows.h>
#include <string>

using namespace std;

struct Node
{
    string key;
    Node* next = nullptr;
};

struct Queue
{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
};

bool QueueIsEmpty(Queue* queue);
void PushBack(Queue* queue, string str);
void PushFront(Queue* queue, string str);
void Pop(Queue* queue);
Queue* CreateQueue(int size);
void ShowQueue(Queue* queue);
void InsertInd(Queue* queue, int ind, string key);
void InsertAfter(Queue* queue, int ind, string key);
void InsertBefore(Queue* queue, int ind, string key);
void InsertKIND(Queue* queue, int ind, int k);
void DeleteKIND(Queue* queue, int ind, int k);
void RemoveElement(Queue* queue, string k);
void AddElements(Queue* queue, int count, int number);
void Sort(Queue* queue, bool vozr);
void ClearQueue(Queue* queue);

// Проверка очереди на пустоту
bool QueueIsEmpty(Queue* queue)
{
    return queue->head == nullptr;
}

// Добавление элемента в конец очереди
void PushBack(Queue* queue, string str)
{
    Node* new_node = new Node;
    new_node->key = str;

    if (QueueIsEmpty(queue))
    {
        queue->head = new_node;
        queue->tail = new_node;
    }
    else
    {
        queue->tail->next = new_node;
        queue->tail = new_node;
    }

    queue->size++;
}

// Удаление первого элемента очереди
void Pop(Queue* queue)
{
    if (QueueIsEmpty(queue))
        return;

    Node* temp = queue->head;
    queue->head = queue->head->next;

    delete temp;
    queue->size--;

    if (queue->head == nullptr)
        queue->tail = nullptr;
}

// Добавление элемента в начало через операции очереди
void PushFront(Queue* queue, string str)
{
    int old_size = queue->size;

    PushBack(queue, str);

    for (int i = 0; i < old_size; i++)
    {
        PushBack(queue, queue->head->key);
        Pop(queue);
    }
}

// Создание очереди
Queue* CreateQueue(int size)
{
    Queue* queue = new Queue;
    string str;

    cout << "Введите ключи элементов:" << endl;

    for (int i = 1; i <= size; i++)
    {
        cout << i << ": ";
        cin >> str;
        PushBack(queue, str);
    }

    return queue;
}

// Вывод очереди
void ShowQueue(Queue* queue)
{
    if (QueueIsEmpty(queue))
    {
        cout << "Очередь пуста!" << endl;
        return;
    }

    Node* current = queue->head;

    while (current != nullptr)
    {
        cout << current->key << " ";
        current = current->next;
    }

    cout << endl;
}

// Вставка элемента по индексу
void InsertInd(Queue* queue, int ind, string key)
{
    int old_size = queue->size;

    if (ind < 0 || ind > old_size)
        return;

    for (int i = 0; i < ind; i++)
    {
        PushBack(queue, queue->head->key);
        Pop(queue);
    }

    PushBack(queue, key);

    for (int i = 0; i < old_size - ind; i++)
    {
        PushBack(queue, queue->head->key);
        Pop(queue);
    }
}

// Вставка элемента после заданного индекса
void InsertAfter(Queue* queue, int ind, string key)
{
    if (ind < 0 || ind >= queue->size)
        return;

    InsertInd(queue, ind + 1, key);
}

// Вставка элемента перед заданным индексом
void InsertBefore(Queue* queue, int ind, string key)
{
    if (ind < 0 || ind >= queue->size)
        return;

    InsertInd(queue, ind, key);
}

// Добавление K элементов начиная с индекса
void InsertKIND(Queue* queue, int ind, int k)
{
    if (ind < 0 || ind > queue->size || k <= 0)
        return;

    string key;

    for (int i = 0; i < k; i++)
    {
        cout << "Введите ключ: ";
        cin >> key;

        InsertInd(queue, ind + i, key);
    }
}

// Удаление K элементов начиная с индекса
void DeleteKIND(Queue* queue, int ind, int k)
{
    int old_size = queue->size;

    if (ind < 0 || ind >= old_size || k <= 0)
        return;
    for (int i = 0; i < ind; i++)
    {
        PushBack(queue, queue->head->key);
        Pop(queue);
    }
    int count = k;

    if (count > old_size - ind)
        count = old_size - ind;

    for (int i = 0; i < count; i++)
        Pop(queue);

    int remaining = old_size - ind - count;

    for (int i = 0; i < remaining; i++)
    {
        PushBack(queue, queue->head->key);
        Pop(queue);
    }
}

// Удаление элементов с заданным ключом
void RemoveElement(Queue* queue, string k)
{
    if (QueueIsEmpty(queue))
    {
        cout << "Очередь пуста!" << endl;
        return;
    }

    int count = queue->size;

    for (int i = 0; i < count; i++)
    {
        if (queue->head->key == k)
            Pop(queue);
        else
        {
            PushBack(queue, queue->head->key);
            Pop(queue);
        }
    }
}

// Добавление нескольких элементов перед заданным номером
void AddElements(Queue* queue, int count, int number)
{
    if (number < 1 || number > queue->size + 1 || count <= 0)
        return;

    InsertKIND(queue, number - 1, count);
}

// Сортировка методом вставки
void Sort(Queue* queue, bool vozr)
{
    Queue sorted;

    while (!QueueIsEmpty(queue))
    {
        string key = queue->head->key;
        Pop(queue);

        int sorted_size = sorted.size;
        int ind = 0;
        while (ind < sorted_size)
        {
            if ((vozr && key < sorted.head->key) ||
                (!vozr && key > sorted.head->key))
                break;

            PushBack(&sorted, sorted.head->key);
            Pop(&sorted);
            ind++;
        }
        for (int i = 0; i < sorted_size - ind; i++)
        {
            PushBack(&sorted, sorted.head->key);
            Pop(&sorted);
        }
        InsertInd(&sorted, ind, key);
    }
    while (!QueueIsEmpty(&sorted))
    {
        PushBack(queue, sorted.head->key);
        Pop(&sorted);
    }
}

// Удаление всей очереди
void ClearQueue(Queue* queue)
{
    while (!QueueIsEmpty(queue))
        Pop(queue);
}


int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n, ind, k;
    string key;

    cout << "Введите количество элементов: ";
    cin >> n;

    Queue* queue = CreateQueue(n);

    cout << "\nИсходная очередь: ";
    ShowQueue(queue);

    cout << "\nДобавление в начало:" << endl;
    cout << "Введите ключ: ";
    cin >> key;
    PushFront(queue, key);
    ShowQueue(queue);

    cout << "\nДобавление в конец:" << endl;
    cout << "Введите ключ: ";
    cin >> key;
    PushBack(queue, key);
    ShowQueue(queue);

    cout << "\nДобавление по индексу:" << endl;
    cout << "Введите индекс: ";
    cin >> ind;
    cout << "Введите ключ: ";
    cin >> key;
    InsertInd(queue, ind, key);
    ShowQueue(queue);

    cout << "\nДобавление после индекса:" << endl;
    cout << "Введите индекс: ";
    cin >> ind;
    cout << "Введите ключ: ";
    cin >> key;
    InsertAfter(queue, ind, key);
    ShowQueue(queue);

    cout << "\nДобавление перед индексом:" << endl;
    cout << "Введите индекс: ";
    cin >> ind;
    cout << "Введите ключ: ";
    cin >> key;
    InsertBefore(queue, ind, key);
    ShowQueue(queue);

    cout << "\nДобавление K элементов:" << endl;
    cout << "Введите индекс: ";
    cin >> ind;
    cout << "Введите количество элементов: ";
    cin >> k;
    InsertKIND(queue, ind, k);
    ShowQueue(queue);

    cout << "\nДобавление элементов перед заданным номером:" << endl;
    cout << "Введите номер: ";
    cin >> ind;
    cout << "Введите количество элементов: ";
    cin >> k;
    AddElements(queue, k, ind);
    ShowQueue(queue);

    cout << "\nУдаление K элементов:" << endl;
    cout << "Введите индекс: ";
    cin >> ind;
    cout << "Введите количество элементов: ";
    cin >> k;
    DeleteKIND(queue, ind, k);
    ShowQueue(queue);

    cout << "\nУдаление элементов с заданным ключом:" << endl;
    cout << "Введите ключ: ";
    cin >> key;
    RemoveElement(queue, key);
    ShowQueue(queue);

    cout << "\nСортировка по возрастанию:" << endl;
    Sort(queue, true);
    ShowQueue(queue);

    cout << "\nСортировка по убыванию:" << endl;
    Sort(queue, false);
    ShowQueue(queue);

    cout << "\nУдаление всей очереди:" << endl;
    ClearQueue(queue);
    ShowQueue(queue);

    delete queue;

    return 0;
}
