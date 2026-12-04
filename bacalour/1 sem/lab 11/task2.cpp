
#include <iostream>
#include <clocale>
using namespace std;

struct Node {
    int data;
    Node* next;
};

struct Stack {
    Node* head;
};

// Создание стека
void createStack(Stack& s) {
    s.head = nullptr;
}

// Проверка на пустоту
bool isEmpty(Stack s) {
    return s.head == nullptr;
}

// Добавление элемента в стек
void push(Stack& s, int data) {
    Node* p = new Node;
    p->data = data;
    p->next = s.head;
    s.head = p;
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

// Вывод стека
void printStack(Stack s) {
    Node* p = s.head;

    cout << "Стек: ";

    while (p != nullptr) {
        cout << p->data << " ";
        p = p->next;
    }

    cout << endl;
}

// Поиск элемента
Node* findElement(Stack s, int data) {
    Node* p = s.head;

    while (p != nullptr) {
        if (p->data == data) {
            return p;
        }
        p = p->next;
    }

    return nullptr;
}

// Вставка по индексу
void insertAt(Stack& s, int data, int index) {
    if (index < 0) return;

    if (index == 0) {
        push(s, data);
        return;
    }

    Node* p = s.head;

    for (int i = 0; i < index - 1 && p != nullptr; i++) {
        p = p->next;
    }

    if (p == nullptr) return;

    Node* n = new Node;
    n->data = data;
    n->next = p->next;
    p->next = n;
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
}

// Вставка после элемента
void insertAfter(Stack& s, int value, int data) {
    Node* p = findElement(s, value);

    if (p == nullptr) return;

    Node* n = new Node;
    n->data = data;
    n->next = p->next;
    p->next = n;
}

// Удаление верхнего элемента
void pop(Stack& s) {
    if (isEmpty(s)) return;

    Node* p = s.head;
    s.head = s.head->next;

    delete p;
}

// Удаление по индексу
void deleteAt(Stack& s, int index) {
    if (index < 0 || isEmpty(s)) return;

    if (index == 0) {
        pop(s);
        return;
    }

    Node* p = s.head;

    for (int i = 0; i < index - 1 && p->next != nullptr; i++) {
        p = p->next;
    }

    if (p->next == nullptr) return;

    Node* temp = p->next;
    p->next = temp->next;

    delete temp;
}

// Добавление k элементов
void insertK(Stack& s, int k) {
    int data;

    for (int i = 0; i < k; i++) {
        cout << "Введите элемент: ";
        cin >> data;
        push(s, data);
    }
}

// Удаление k элементов с вершины
void deleteK(Stack& s, int k) {
    for (int i = 0; i < k && !isEmpty(s); i++) {
        pop(s);
    }
}

// Сортировка вставками по возрастанию
void sortAscending(Stack& s) {
    Node* sorted = nullptr;
    Node* p = s.head;

    while (p != nullptr) {
        Node* next = p->next;

        if (sorted == nullptr || p->data < sorted->data) {
            p->next = sorted;
            sorted = p;
        } else {
            Node* temp = sorted;

            while (temp->next != nullptr &&
                   temp->next->data <= p->data) {
                temp = temp->next;
            }

            p->next = temp->next;
            temp->next = p;
        }

        p = next;
    }

    s.head = sorted;
}

// Сортировка вставками по убыванию
void sortDescending(Stack& s) {
    Node* sorted = nullptr;
    Node* p = s.head;

    while (p != nullptr) {
        Node* next = p->next;

        if (sorted == nullptr || p->data > sorted->data) {
            p->next = sorted;
            sorted = p;
        } else {
            Node* temp = sorted;

            while (temp->next != nullptr &&
                   temp->next->data >= p->data) {
                temp = temp->next;

}

            p->next = temp->next;
            temp->next = p;
        }

        p = next;
    }

    s.head = sorted;
}

// Удвоение стека
void doubleStack(Stack& s) {
    if (isEmpty(s)) return;

    Node* p = s.head;

    while (p != nullptr) {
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

    cout << "\nИсходный стек: ";
    printStack(s);

    push(s, 5);

    cout << "После добавления: ";
    printStack(s);

    insertAt(s, 15, 2);

    cout << "После вставки по индексу: ";
    printStack(s);

    insertBefore(s, 20, 17);
    insertAfter(s, 30, 40);

    cout << "После вставки элементов: ";
    printStack(s);

    deleteAt(s, 1);

    cout << "После удаления: ";
    printStack(s);

    sortAscending(s);

    cout << "Сортировка по возрастанию: ";
    printStack(s);

    sortDescending(s);

    cout << "Сортировка по убыванию: ";
    printStack(s);

    doubleStack(s);

    cout << "После удвоения стека: ";
    printStack(s);

    clearStack(s);

    cout << "Стек очищен" << endl;

    return 0;
}




