
#include <iostream>
#include <clocale>
using namespace std;

struct Node {
    int data;
    Node* next;
};

struct Queue {
    Node* head;
    Node* tail;
};

// Создание очереди
void createQueue(Queue& q) {
    q.head = nullptr;
    q.tail = nullptr;
}

// Проверка на пустоту
bool isEmpty(Queue q) {
    return q.head == nullptr;
}

// Добавление в конец
void pushBack(Queue& q, int data) {
    Node* p = new Node;
    p->data = data;
    p->next = nullptr;

    if (isEmpty(q)) {
        q.head = p;
        q.tail = p;
    } else {
        q.tail->next = p;
        q.tail = p;
    }
}

// Добавление в начало
void pushFront(Queue& q, int data) {
    Node* p = new Node;
    p->data = data;
    p->next = q.head;

    q.head = p;

    if (q.tail == nullptr) {
        q.tail = p;
    }
}

// Вывод очереди
void printQueue(Queue q) {
    Node* p = q.head;

    while (p != nullptr) {
        cout << p->data << " ";
        p = p->next;
    }

    cout << endl;
}

// Поиск элемента
Node* findElement(Queue q, int data) {
    Node* p = q.head;

    while (p != nullptr) {
        if (p->data == data) {
            return p;
        }
        p = p->next;
    }

    return nullptr;
}

// Вставка по индексу
void insertAt(Queue& q, int data, int index) {
    if (index < 0) return;

    if (index == 0) {
        pushFront(q, data);
        return;
    }

    Node* p = q.head;

    for (int i = 0; i < index - 1 && p != nullptr; i++) {
        p = p->next;
    }

    if (p == nullptr) return;

    Node* n = new Node;
    n->data = data;
    n->next = p->next;
    p->next = n;

    if (n->next == nullptr) {
        q.tail = n;
    }
}

// Вставка перед элементом
void insertBefore(Queue& q, int value, int data) {
    if (q.head == nullptr) return;

    if (q.head->data == value) {
        pushFront(q, data);
        return;
    }

    Node* p = q.head;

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
void insertAfter(Queue& q, int value, int data) {
    Node* p = findElement(q, value);

    if (p == nullptr) return;

    Node* n = new Node;
    n->data = data;
    n->next = p->next;
    p->next = n;

    if (n->next == nullptr) {
        q.tail = n;
    }
}

// Удаление первого элемента
void popFront(Queue& q) {
    if (isEmpty(q)) return;

    Node* p = q.head;
    q.head = q.head->next;

    if (q.head == nullptr) {
        q.tail = nullptr;
    }

    delete p;
}

// Удаление последнего элемента
void popBack(Queue& q) {
    if (isEmpty(q)) return;

    if (q.head == q.tail) {
        delete q.head;
        q.head = nullptr;
        q.tail = nullptr;
        return;
    }

    Node* p = q.head;

    while (p->next != q.tail) {
        p = p->next;
    }

    delete q.tail;
    q.tail = p;
    q.tail->next = nullptr;
}

// Удаление по индексу
void deleteAt(Queue& q, int index) {
    if (index < 0 || isEmpty(q)) return;

    if (index == 0) {
        popFront(q);
        return;
    }

    Node* p = q.head;

    for (int i = 0; i < index - 1 && p->next != nullptr; i++) {
        p = p->next;
    }

    if (p->next == nullptr) return;

    Node* temp = p->next;
    p->next = temp->next;

    if (temp == q.tail) {
        q.tail = p;
    }

    delete temp;
}

// Добавление k элементов
void insertK(Queue& q, int k) {
    int data;

    for (int i = 0; i < k; i++) {
        cin >> data;
        pushBack(q, data);
    }
}

// Удаление k элементов с начала
void deleteK(Queue& q, int k) {
    for (int i = 0; i < k && !isEmpty(q); i++) {
        popFront(q);
    }
}

// Сортировка вставками по возрастанию
void sortAscending(Queue& q) {
    Node* sorted = nullptr;
    Node* p = q.head;

    while (p != nullptr) {
        Node* next = p->next;

        if (sorted == nullptr || p->data < sorted->data) {
            p->next = sorted;
            sorted = p;
        } else {
            Node* temp = sorted;

            while (temp->next != nullptr && temp->next->data <= p->data) {
                temp = temp->next;
            }

            p->next = temp->next;
            temp->next = p;
        }

        p = next;
    }

    q.head = sorted;
    q.tail = q.head;

    while (q.tail != nullptr && q.tail->next != nullptr) {
        q.tail = q.tail->next;
    }
}

// Сортировка вставками по убыванию
void sortDescending(Queue& q) {
    Node* sorted = nullptr;
    Node* p = q.head;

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

    q.head = sorted;
    q.tail = q.head;

    while (q.tail != nullptr && q.tail->next != nullptr) {
        q.tail = q.tail->next;
    }
}

// Удвоение очереди
void doubleQueue(Queue& q) {
    if (isEmpty(q)) return;

    Node* p = q.head;

    while (p != nullptr) {
        pushBack(q, p->data);
        p = p->next;
    }
}

// Очистка очереди
void clearQueue(Queue& q) {
    while (!isEmpty(q)) {
        popFront(q);
    }
}

//Ввод очереди 
void inputQueue(Queue& q) {
    int n, data;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter element: ";
        cin >> data;
        pushBack(q, data);
    }
}
int main() {
    setlocale(LC_ALL, ".UTF8");
    Queue q;
    createQueue(q);
    inputQueue(q);

    cout << "Исходная очередь: ";
    printQueue(q);

    pushBack(q, 10);
    pushBack(q, 20);
    pushBack(q, 30);

    cout << "После добавления в конец: ";
    printQueue(q);

    pushFront(q, 5);

    cout << "После добавления в начало: ";
    printQueue(q);

    insertAt(q, 15, 2);

    cout << "После вставки по индексу: ";
    printQueue(q);

    insertBefore(q, 20, 17);
    insertAfter(q, 30, 40);

    cout << "После вставки элементов: ";
    printQueue(q);

    deleteAt(q, 1);

    cout << "После удаления элементов: ";
    printQueue(q);

    sortAscending(q);

    cout << "Сортировка вставкой по возрастанию: ";
    printQueue(q);

    sortDescending(q);

    cout << "Сортировка вставкой по убыванию: ";
    printQueue(q);

    doubleQueue(q);

    cout << "После удвоения очереди: ";
    printQueue(q);

    clearQueue(q);

    return 0;
}