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
    int size;
};
//Создание очереди
void createQueue(Queue& q) {
    q.head = nullptr;
    q.tail = nullptr;
    q.size = 0;
}
//Проверка на пустоту
bool isEmpty(const Queue& q) {
    return q.head == nullptr;
}
//Получение размера очереди
int getSize(const Queue& q) {
    return q.size;
}
//Добавление элемента в конец очереди
void pushBack(Queue& q, int data) {
    Node* p = new Node{data, nullptr};
    if (isEmpty(q)) {
        q.head = p;
        q.tail = p;
    }
    else {
        q.tail->next = p;
        q.tail = p;
    }
    q.size++;
}
//Добавление элемента в начало очереди
void pushFront(Queue& q, int data) {
    Node* p = new Node{data, q.head};
    q.head = p;
    if (q.tail == nullptr)
        q.tail = p;
    q.size++;
}
//Вывод очереди
void printQueue(const Queue& q) {
    Node* p = q.head;
    while (p != nullptr) {
        cout << p->data << " -> ";
        p = p->next;
    }
    cout << "NULL" << endl;
    cout << "Размер очереди: " << q.size << endl;
}
//Поиск элемента
Node* findElement(const Queue& q, int data) {
    Node* p = q.head;
    while (p != nullptr) {
        if (p->data == data)
            return p;
        p = p->next;
    }
    return nullptr;
}
//Вставка по индексу
void insertAt(Queue& q, int data, int index) {
    if (index < 0 || index > q.size)
        return;
    if (index == 0) {
        pushFront(q, data);
        return;
    }
    if (index == q.size) {
        pushBack(q, data);
        return;
    }
    Node* p = q.head;
    for (int i = 0; i < index - 1; i++)
        p = p->next;
    Node* n = new Node{data, p->next};
    p->next = n;
    q.size++;
}
//Вставка перед заданным элементом
void insertBefore(Queue& q, int value, int data) {
    if (isEmpty(q))
        return;
    if (q.head->data == value) {
        pushFront(q, data);
        return;
    }
    Node* p = q.head;
    while (p->next != nullptr && p->next->data != value)
        p = p->next;
    if (p->next == nullptr)
        return;
    Node* n = new Node{data, p->next};
    p->next = n;
    q.size++;
}
//Вставка после заданного элемента
void insertAfter(Queue& q, int value, int data) {
    Node* p = findElement(q, value);
    if (p == nullptr)
        return;
    Node* n = new Node{data, p->next};
    p->next = n;
    if (n->next == nullptr)
        q.tail = n;
    q.size++;
}
//Удаление первого элемента
void popFront(Queue& q) {
    if (isEmpty(q))
        return;
    Node* p = q.head;
    q.head = q.head->next;
    if (q.head == nullptr)
        q.tail = nullptr;
    delete p;
    q.size--;
}
//Удаление последнего элемента
void popBack(Queue& q) {
    if (isEmpty(q))
        return;
    if (q.head == q.tail) {
        delete q.head;
        q.head = nullptr;
        q.tail = nullptr;
        q.size--;
        return;
    }
    Node* p = q.head;
    while (p->next != q.tail)
        p = p->next;
    delete q.tail;
    q.tail = p;
    q.tail->next = nullptr;
    q.size--;
}
//Удаление по индексу
void deleteAt(Queue& q, int index) {
    if (index < 0 || index >= q.size)
        return;
    if (index == 0) {
        popFront(q);
        return;
    }
    Node* p = q.head;
    for (int i = 0; i < index - 1; i++)
        p = p->next;
    Node* temp = p->next;
    p->next = temp->next;
    if (temp == q.tail)
        q.tail = p;
    delete temp;
    q.size--;
}
//Вставка K элементов, начиная с заданного индекса
void insertK(Queue& q, int index, int k) {
    if (index < 0 || index > q.size || k < 0) {
        cout << "Неверный индекс или количество!\n";
        return;
    }
    int data;
    for (int i = 0; i < k; i++) {
        cout << "Введите элемент: ";
        cin >> data;
        insertAt(q, data, index + i);
        cout << "После добавления элемента: ";
        printQueue(q);
    }
}
//Удаление K элементов, начиная с заданного индекса
void deleteK(Queue& q, int index, int k) {
    if (index < 0 || index >= q.size || k < 0) {
        cout << "Неверный индекс или количество!\n";
        return;
    }
    cout << "\nУдаление элементов:\n";
    for (int i = 0; i < k && index < q.size; i++) {
        cout << "Удаляем элемент: ";
        Node* p = q.head;
        for (int j = 0; j < index; j++)
            p = p->next;
        cout << p->data << endl;
        deleteAt(q, index);
        cout << "Очередь после удаления: ";
        printQueue(q);
    }
}
//Сортировка вставками по возрастанию
void sortV(Queue& q) {
    if (isEmpty(q)) return;
    Node* sorted = nullptr;
    Node* p = q.head;
    int step = 1;
    cout << "\nСортировка очереди вставками\n";
    cout << "Исходная очередь: ";
    printQueue(q);
    while (p != nullptr) {
        Node* next = p->next;
        Node* temp = sorted;
        Node* prev = nullptr;
        cout << "\nШаг " << step++ << endl;
        cout << "Берём элемент: " << p->data << endl;
        while (temp != nullptr && temp->data <= p->data) {
            cout << "Сравниваем " << p->data << " и " << temp->data << endl;
            prev = temp;
            temp = temp->next;
        }
        if (prev == nullptr) {
            cout << "Вставляем " << p->data << " в начало\n";
            p->next = sorted;
            sorted = p;
        }
        else {
            cout << "Вставляем " << p->data << " после " << prev->data << endl;
            p->next = temp;
            prev->next = p;
        }
        cout << "Очередь после вставки: ";
        Node* current = sorted;
        while (current != nullptr) {
            cout << current->data << " -> ";
            current = current->next;
        }
        cout << "NULL\n";
        p = next;
    }
    q.head = sorted;
    q.tail = sorted;
    while (q.tail->next != nullptr)
        q.tail = q.tail->next;
    cout << "\nИтоговая очередь: ";
    printQueue(q);
}
//Удвоение очереди
void doubleQueue(Queue& q) {
    if (isEmpty(q))
        return;
    int oldSize = q.size;
    Node* p = q.head;
    for (int i = 0; i < oldSize; i++) {
        pushBack(q, p->data);
        p = p->next;
    }
}
//Очистка очереди
void clearQueue(Queue& q) {
    while (!isEmpty(q))
        popFront(q);
}
//Ввод очереди
void inputQueue(Queue& q) {
    int n, data;
    cout << "Введите количество элементов: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Введите элемент: ";
        cin >> data;
        pushBack(q, data);
    }
}
int main() {
    setlocale(LC_ALL, ".UTF8");
    Queue q;
    createQueue(q);
    inputQueue(q);

    cout << "\nИсходная очередь:\n";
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
   
    cout << "После вставки элементов перед заданным элементом: ";
    printQueue(q);

    insertAfter(q, 30, 40);

    cout << "После вставки элементов после заданного элемента: ";
    printQueue(q);

    int index, k;
    cout << "\nВведите индекс для добавления: ";
    cin >> index;
    cout << "Сколько элементов добавить: ";
    cin >> k;
    insertK(q, index, k);

    cout << "\nОчередь после добавления K элементов:\n";
    printQueue(q);

    cout << "\nВведите индекс для удаления: ";
    cin >> index;
    cout << "Сколько элементов удалить: ";
    cin >> k;
    deleteK(q, index, k);

    cout << "\nОчередь после удаления K элементов:\n";
    printQueue(q);

    sortV(q);

    doubleQueue(q);
    cout << "\nПосле удвоения очереди:\n";
    printQueue(q);

    clearQueue(q);
    cout << "\nПосле очистки:\n";
    printQueue(q);
    return 0;
}




