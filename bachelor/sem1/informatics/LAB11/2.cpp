#include <iostream>
#include <windows.h>

using namespace std;
struct Node
{
	int data;
	Node* next_ptr;
};

struct Stack
{
	Node* head;
	int size;
};

void SetNode(Node*& temp, int data, Node* next_ptr)
{
	temp = new Node;
	temp->next_ptr = next_ptr;
	temp->data = data;
	return;
}

void SetStack(Stack& MyStack)
{
	MyStack.head = nullptr;
	MyStack.size = 0;
	return;
}

bool IsEmpty(const Stack& MyStack)
{
	return MyStack.head == nullptr;
}

int Top(const Stack& MyStack)
{
	if (!IsEmpty(MyStack))
		return MyStack.head->data;
	return -1; // Если стек пуст
}


void Push(Stack& MyStack, const int& data)
{
	Node* new_node;
	SetNode(new_node, data, MyStack.head);
	MyStack.head = new_node;
	MyStack.size++;
	return;
}
void Pop(Stack& MyStack)
{
	if (MyStack.head != nullptr)
	{
		Node* delete_element = MyStack.head;
		MyStack.head = MyStack.head->next_ptr;
		delete delete_element;
		MyStack.size--;
	}
	return;
}

void ClearStack(Stack& MyStack)
{
	while (MyStack.head != NULL)
	{
		Node* delete_element = MyStack.head;
		MyStack.head = MyStack.head->next_ptr;
		delete delete_element;
		MyStack.size--;
	}
	return;
}
void Show(const Stack& MyStack)
{
	if (IsEmpty(MyStack))
	{
		cout << "Стек пуст!" << endl;
		return;
	}

	Node* temp = MyStack.head;

	while (temp != NULL)
	{
		cout << temp->data << ' ';
		temp = temp->next_ptr;
	}

	cout << endl;
}

void PushFront(Stack& MyStack, int data)
{
	Push(MyStack, data);
}

void PushBack(Stack& MyStack, int data)
{
	Stack tempStack;
	SetStack(tempStack);

	while (!IsEmpty(MyStack))
	{
		Push(tempStack, Top(MyStack));
		Pop(MyStack);
	}
	Push(MyStack, data);
	while (!IsEmpty(tempStack))
	{
		Push(MyStack, Top(tempStack));
		Pop(tempStack);
	}
}

void InsertInd(Stack& MyStack, int ind, int data)
{
	if (ind < 0 || ind > MyStack.size) return;

	Stack tempStack;
	SetStack(tempStack);
	int i = 0;
	for (i = 0; i < ind;i++)
	{
		Push(tempStack, Top(MyStack));
		Pop(MyStack);
	}
	Push(MyStack, data);
	while (!IsEmpty(tempStack))
	{
		Push(MyStack, Top(tempStack));
		Pop(tempStack);
	}
}

void InsertAfter(Stack& MyStack, int ind, int data)
{
	if (ind < 0 || ind >= MyStack.size) return;
	Stack tempStack;
	SetStack(tempStack);
	int i = 0;
	for (i = 0; i < ind + 1;i++)
	{
		Push(tempStack, Top(MyStack));
		Pop(MyStack);
	}
	Push(MyStack, data);
	while (!IsEmpty(tempStack))
	{
		Push(MyStack, Top(tempStack));
		Pop(tempStack);
	}
}
void InsertBefore(Stack& MyStack, int ind, int data)
{
	InsertInd(MyStack, ind, data);
}
void InsertBeforeVal(Stack& MyStack, int target, int data)
{
	if (IsEmpty(MyStack)) return;

	Stack tempStack;
	SetStack(tempStack);

	// Перекладываем элементы во временный стек, пока не встретим target на вершине
	while (!IsEmpty(MyStack) && Top(MyStack) != target)
	{
		Push(tempStack, Top(MyStack));
		Pop(MyStack);
	}

	// Если элемент найден (стек не опустел), кладем новое значение перед ним
	if (!IsEmpty(MyStack))
	{
		Push(MyStack, data);
	}

	// Возвращаем всё обратно
	while (!IsEmpty(tempStack))
	{
		Push(MyStack, Top(tempStack));
		Pop(tempStack);
	}
}

void InsertAfterVal(Stack& MyStack, int target, int data)
{
	if (IsEmpty(MyStack)) return;

	Stack tempStack;
	SetStack(tempStack);

	// Перекладываем элементы, пока не найдем target
	while (!IsEmpty(MyStack) && Top(MyStack) != target)
	{
		Push(tempStack, Top(MyStack));
		Pop(MyStack);
	}

	// Если элемент найден, сначала перекладываем сам target, а потом кладем новое значение
	if (!IsEmpty(MyStack))
	{
		Push(tempStack, Top(MyStack));
		Pop(MyStack);
		Push(MyStack, data);
	}

	// Возвращаем всё обратно
	while (!IsEmpty(tempStack))
	{
		Push(MyStack, Top(tempStack));
		Pop(tempStack);
	}
}


void InsertKIND(Stack& MyStack, int ind, int k)
{
	if (ind < 0 || ind >= MyStack.size || k <= 0) return;

	Stack tempStack;
	SetStack(tempStack);

	for (int i = 0; i < ind + 1; i++)
	{
		Push(tempStack, Top(MyStack));
		Pop(MyStack);
	}

	for (int i = 0; i < k; i++)
	{
		int val;
		cout << "Введите элемент: ";
		cin >> val;
		Push(MyStack, val);
	}

	while (!IsEmpty(tempStack))
	{
		Push(MyStack, Top(tempStack));
		Pop(tempStack);
	}
}

void DeleteKIND(Stack& MyStack, int ind, int k)
{
	if (ind < 0 || ind >= MyStack.size || k <= 0) return;

	Stack tempStack;
	SetStack(tempStack);

	for (int i = 0; i < ind; i++)
	{
		Push(tempStack, Top(MyStack));
		Pop(MyStack);
	}

	for (int i = 0; i < k && !IsEmpty(MyStack); i++)
	{
		Pop(MyStack);
	}

	while (!IsEmpty(tempStack))
	{
		Push(MyStack, Top(tempStack));
		Pop(tempStack);
	}
}

void Sort(Stack& MyStack)
{
	Stack tempStack;
	SetStack(tempStack);
	int step = 1;

	while (!IsEmpty(MyStack))
	{
		int value = Top(MyStack);
		Pop(MyStack);

		while (!IsEmpty(tempStack) && Top(tempStack) > value)
		{
			Push(MyStack, Top(tempStack));
			Pop(tempStack);
		}

		Push(tempStack, value);

		// Вывод отсортированной части (tempStack) по правилам LIFO
		cout << "Шаг " << step++ << " (отсортированная часть): ";
		Stack printStack;
		SetStack(printStack);
		while (!IsEmpty(tempStack))
		{
			Push(printStack, Top(tempStack));
			Pop(tempStack);
		}
		while (!IsEmpty(printStack))
		{
			cout << Top(printStack) << ' ';
			Push(tempStack, Top(printStack));
			Pop(printStack);
		}
		cout << endl;
	}

	// Перекладываем отсортированный стек обратно в MyStack
	while (!IsEmpty(tempStack))
	{
		Push(MyStack, Top(tempStack));
		Pop(tempStack);
	}
}


int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	Stack MyStack;
	SetStack(MyStack);

	int n, value, ind, k, target;

	cout << "===== РАБОТА СО СТЕКОМ =====" << endl;

	cout << "\n1. Создание стека" << endl;
	cout << "Введите количество элементов: ";
	cin >> n;

	for (int i = 0; i < n; i++)
	{
		cout << "Введите элемент: ";
		cin >> value;
		Push(MyStack, value);
	}
	Show(MyStack);

	cout << "\n2. Добавление в начало (PushFront)" << endl;
	cout << "Введите значение: ";
	cin >> value;
	PushFront(MyStack, value);
	Show(MyStack);

	cout << "\n3. Добавление в конец (PushBack)" << endl;
	cout << "Введите значение: ";
	cin >> value;
	PushBack(MyStack, value);
	Show(MyStack);

	cout << "\n4. Вставка по индексу (InsertInd)" << endl;
	cout << "Введите индекс: ";
	cin >> ind;
	cout << "Введите значение: ";
	cin >> value;
	InsertInd(MyStack, ind, value);
	Show(MyStack);

	cout << "\n5. Вставка после индекса (InsertAfter)" << endl;
	cout << "Введите индекс: ";
	cin >> ind;
	cout << "Введите значение: ";
	cin >> value;
	InsertAfter(MyStack, ind, value);
	Show(MyStack);

	cout << "\n6. Вставка перед индексом (InsertBefore)" << endl;
	cout << "Введите индекс: ";
	cin >> ind;
	cout << "Введите значение: ";
	cin >> value;
	InsertBefore(MyStack, ind, value);
	Show(MyStack);

	cout << "\n6.1. Вставка перед значением (InsertBeforeVal)" << endl;
	cout << "Введите значение элемента: ";
	cin >> target;
	cout << "Введите новое значение: ";
	cin >> value;
	InsertBeforeVal(MyStack, target, value);
	Show(MyStack);

	cout << "\n6.2. Вставка после значения (InsertAfterVal)" << endl;
	cout << "Введите значение элемента: ";
	cin >> target;
	cout << "Введите новое значение: ";
	cin >> value;
	InsertAfterVal(MyStack, target, value);
	Show(MyStack);


	cout << "\n7. Вставка K элементов (InsertKIND)" << endl;
	cout << "Введите индекс: ";
	cin >> ind;
	cout << "Введите количество элементов: ";
	cin >> k;
	InsertKIND(MyStack, ind, k);
	Show(MyStack);

	cout << "\n8. Удаление K элементов (DeleteKIND)" << endl;
	cout << "Введите индекс: ";
	cin >> ind;
	cout << "Введите количество элементов: ";
	cin >> k;
	DeleteKIND(MyStack, ind, k);
	Show(MyStack);

	cout << "\n9. Просмотр верхнего элемента (Top)" << endl;
	cout << "Верхний элемент: " << Top(MyStack) << endl;

	cout << "\n10. Удаление верхнего элемента (Pop)" << endl;
	Pop(MyStack);
	Show(MyStack);

	cout << "\n11. Сортировка (Sort)" << endl;
	Sort(MyStack);
	Show(MyStack);

	cout << "\n12. Очистка стека (ClearStack)" << endl;
	ClearStack(MyStack);
	Show(MyStack);

	cout << "\nРазмер стека: " << MyStack.size << endl;

	return 0;
}
