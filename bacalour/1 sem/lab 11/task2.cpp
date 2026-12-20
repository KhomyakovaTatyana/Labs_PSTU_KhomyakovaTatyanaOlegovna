#include <iostream>
#include <clocale>
using namespace std;
struct Node {
    int data;
    Node* next;
};
struct Stack {
    Node* head;
    int size;
};
// Создание стека
void createStack(Stack& s) {
    s.head = nullptr;
    s.size = 0;
}
// Проверка на пустоту
bool isEmpty(Stack s) {
    return s.size == 0;
}
// Получение размера стека
int getSize(Stack s) {
    return s.size;
}
// Вывод стека
void printStack(Stack s) {
    Node* p = s.head;
    while (p != nullptr) {
        cout << p->data << " -> ";
        p = p->next;
    }
    cout << "NULL" << endl;
    cout << "Размер стека: " << s.size << endl;
}
// Добавление элемента в стек
void push(Stack& s, int data) {
    Node* p = new Node;
    p->data = data;
    p->next = s.head;
    s.head = p;
    s.size++;
}
// Ввод стека
void inputStack(Stack& s) {
    int n, data;
    cout << "Введите количество элементов: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Введите элемент: ";
        cin >> data;
        push(s, data);
    }
}
// Поиск элемента
Node* findElement(Stack s, int data) {
    Node* p = s.head;
    while (p != nullptr) {
        if (p->data == data) return p;
        p = p->next;
    }
    return nullptr;
}
// Вставка по индексу
void insertAt(Stack& s, int data, int index) {
    if (index < 0 || index > s.size) {
        cout << "Некорректный индекс!" << endl;
        return;
    }
    if (index == 0) {
        push(s, data);
        return;
    }
    Node* p = s.head;
    for (int i = 0; i < index - 1; i++) {
        p = p->next;
    }
    Node* n = new Node;
    n->data = data;
    n->next = p->next;
    p->next = n;
    s.size++;
}
// Вставка перед элементом
void insertBefore(Stack& s, int value, int data) {
    if (s.head == nullptr) return;
    if (s.head->data == value) {
        push(s, data);
        return;
    }
    Node* p = s.head;
    while (p->next != nullptr && p->next->data != value) {
        p = p->next;
    }
    if (p->next == nullptr) return;
    Node* n = new Node;
    n->data = data;
    n->next = p->next;
    p->next = n;
    s.size++;
}
// Вставка после элемента
void insertAfter(Stack& s, int value, int data) {
    Node* p = findElement(s, value);
    if (p == nullptr) return;
    Node* n = new Node;
    n->data = data;
    n->next = p->next;
    p->next = n;
    s.size++;
}
// Удаление верхнего элемента
void pop(Stack& s) {
    if (isEmpty(s)) return;
    Node* p = s.head;
    s.head = s.head->next;
    delete p;
    s.size--;
}
// Удаление по индексу
void deleteAt(Stack& s, int index) {
    if (index < 0 || index >= s.size) {
        cout << "Некорректный индекс!" << endl;
        return;
    }
    if (index == 0) {
        pop(s);
        return;
    }
    Node* p = s.head;
    for (int i = 0; i < index - 1; i++) {
        p = p->next;
    }
    Node* temp = p->next;
    p->next = temp->next;
    delete temp;
    s.size--;
}
// Добавление K элементов по заданному индексу
void insertK(Stack& s, int index, int k) {
    if (index < 0 || index > s.size || k < 0) {
        cout << "Некорректные данные!" << endl;
        return;
    }
    int data;
    for (int i = 0; i < k; i++) {
        cout << "Введите элемент: ";
        cin >> data;
        insertAt(s, data, index + i);
        cout << "После добавления элемента " << i + 1 << ":" << endl;
        printStack(s);
    }
}
// Удаление K элементов начиная с заданного индекса
void deleteK(Stack& s, int index, int k) {
    if (index < 0 || index >= s.size || k < 0) {
        cout << "Некорректные данные!" << endl;
        return;
    }
    for (int i = 0; i < k && index < s.size; i++) {
        Node* p = s.head;
        for (int j = 0; j < index; j++) {
            p = p->next;
        }
        cout << "Удалён элемент: " << p->data << endl;
        deleteAt(s, index);
        printStack(s);
    }
}
// Сортировка вставками по возрастанию
void sortAscending(Stack& s) {
    cout << "\nСортировка вставками по возрастанию:" << endl;
    Node* sorted = nullptr;
    Node* p = s.head;
    int step = 1;
    while (p != nullptr) {
        Node* next = p->next;
        cout << "\nШаг " << step++ << ": вставляем " << p->data << endl;
        if (sorted == nullptr || p->data < sorted->data) {
            cout << "Вставляем в начало отсортированной части." << endl;
            p->next = sorted;
            sorted = p;
        } else {
            Node* temp = sorted;
            while (temp->next != nullptr && temp->next->data <= p->data) {
                cout << "Сравниваем " << p->data << " и " << temp->next->data << endl;
                temp = temp->next;
            }
            p->next = temp->next;
            temp->next = p;
        }
        s.head = sorted;
        cout << "Состояние стека:" << endl;
        printStack(s);
        p = next;
    }
    s.head = sorted;
}
// Удвоение стека
void doubleStack(Stack& s) {
    if (isEmpty(s)) return;
    Node* p = s.head;
    int oldSize = s.size;
    for (int i = 0; i < oldSize; i++) {
        push(s, p->data);
        p = p->next;
    }
}
// Очистка стека
void clearStack(Stack& s) {
    while (!isEmpty(s)) {
        pop(s);
    }
}
int main() {
    setlocale(LC_ALL, ".UTF8");
    Stack s;
    createStack(s);

    inputStack(s);

    cout << "\nИсходный стек:" << endl;
    printStack(s);

    push(s, 5);
    cout << "\nПосле добавления элемента:" << endl;
    printStack(s);

    insertAt(s, 15, 2);
    cout << "\nПосле вставки по индексу:" << endl;
    printStack(s);

    insertBefore(s, 20, 17);
    cout << "\nПосле вставки элементов перед заданным элементом:" << endl;
    printStack(s);

    insertAfter(s, 30, 40);
    cout << "\nПосле вставки элементов после заданного элемента:" << endl;
    printStack(s);


    deleteAt(s, 1);
    cout << "\nПосле удаления:" << endl;
    printStack(s);

    int index, k;
    cout << "\nВведите индекс для добавления K элементов: ";
    cin >> index;
    cout << "Введите K: ";
    cin >> k;
    insertK(s, index, k);

    cout << "\nСтек после добавления K элементов:" << endl;
    printStack(s);

    cout << "\nВведите индекс для удаления K элементов: ";
    cin >> index;
    cout << "Введите K: ";
    cin >> k;
    deleteK(s, index, k);

    cout << "\nСтек после удаления K элементов:" << endl;
    printStack(s);

    sortAscending(s);
    cout << "\nСортировка по возрастанию завершена:" << endl;
    printStack(s);

    doubleStack(s);
    cout << "\nПосле удвоения стека:" << endl;
    printStack(s);

    clearStack(s);
    cout << "\nСтек очищен." << endl;
    printStack(s);

    return 0;
}




