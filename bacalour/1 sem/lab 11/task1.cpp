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

// Создание очереди
void createQueue(Queue& q) {
    q.head = nullptr;
    q.tail = nullptr;
    q.size = 0;
}

// Проверка на пустоту
bool isEmpty(const Queue& q) {
    return q.head == nullptr;
}

// Получение размера очереди
int getSize(const Queue& q) {
    return q.size;
}

// Добавление элемента в конец очереди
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

// Удаление первого элемента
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

// Вывод очереди
void printQueue(const Queue& q) {
    Node* p = q.head;
    while (p != nullptr) {
        cout << p->data << " -> ";
        p = p->next;
    }
    cout << "NULL" << endl;
    cout << "Размер очереди: " << q.size << endl;
}

// Вставка по индексу
void insertAt(Queue& q, int data, int index) {
    if (index < 0 || index > q.size)
        return;
    int oldSize = q.size;
    for (int i = 0; i < oldSize; i++) {
        if (i == index)
            pushBack(q, data);
        int value = q.head->data;
        popFront(q);
        pushBack(q, value);
    }
    if (index == oldSize)
        pushBack(q, data);
    cout << "Очередь после вставки по индексу: ";
    printQueue(q);
}

// Вставка перед заданным элементом
void insertBefore(Queue& q, int value, int data) {
    int oldSize = q.size;
    bool found = false;
    for (int i = 0; i < oldSize; i++) {
        int x = q.head->data;
        if (!found && x == value) {
            pushBack(q, data);
            found = true;
        }
        popFront(q);
        pushBack(q, x);
    }
    if (!found)
        cout << "Элемент не найден!\n";
    cout << "Очередь после вставки перед элементом: ";
    printQueue(q);
}

// Вставка после заданного элемента
void insertAfter(Queue& q, int value, int data) {
    int oldSize = q.size;
    bool found = false;
    for (int i = 0; i < oldSize; i++) {
        int x = q.head->data;
        popFront(q);
        pushBack(q, x);
        if (!found && x == value) {
            pushBack(q, data);
            found = true;
        }
    }
    if (!found)
        cout << "Элемент не найден!\n";
    cout << "Очередь после вставки после элемента: ";
    printQueue(q);
}

// Вставка K элементов, начиная с заданного индекса
void insertK(Queue& q, int index, int k) {
    if (index < 0 || index > q.size || k < 0) {
        cout << "Неверный индекс или количество!\n";
        return;
    }
    int oldSize = q.size;
    int data;
    for (int i = 0; i < oldSize; i++) {
        if (i == index) {
            for (int j = 0; j < k; j++) {
                cout << "Введите элемент: ";
                cin >> data;
                pushBack(q, data);
            }
        }
        int value = q.head->data;
        popFront(q);
        pushBack(q, value);
    }
    if (index == oldSize) {
        for (int j = 0; j < k; j++) {
            cout << "Введите элемент: ";
            cin >> data;
            pushBack(q, data);
        }
    }
    cout << "После добавления K элементов: ";
    printQueue(q);
}

// Удаление K элементов, начиная с заданного индекса
void deleteK(Queue& q, int index, int k) {
    if (index < 0 || index >= q.size || k < 0) {
        cout << "Неверный индекс или количество!\n";
        return;
    }
    int oldSize = q.size;
    if (index + k > oldSize)
        k = oldSize - index;
    cout << "\nУдаление элементов:\n";
    for (int i = 0; i < oldSize; i++) {
        if (i >= index && i < index + k) {
            cout << "Удаляем элемент: " << q.head->data << endl;
            popFront(q);
        }
        else {
            int data = q.head->data;
            popFront(q);
            pushBack(q, data);

}
    }
    cout << "Очередь после удаления K элементов: ";
    printQueue(q);
}

// Сортировка вставками по возрастанию
void sortV(Queue& q) {
    if (isEmpty(q))
        return;
    Queue sorted;
    createQueue(sorted);
    int n = q.size;
    int step = 1;
    cout << "\nСортировка очереди вставками\n";
    cout << "Исходная очередь: ";
    printQueue(q);
    for (int i = 0; i < n; i++) {
        int value = q.head->data;
        popFront(q);
        cout << "\n===================================\n";
        cout << "\nШаг " << step++ << endl;
        cout << "Берём элемент: " << value << endl;
        int sortedSize = sorted.size;
        bool inserted = false;
        for (int j = 0; j < sortedSize; j++) {
            int current = sorted.head->data;
            cout << "Сравниваем " << value << " и " << current << endl;
            popFront(sorted);
            if (!inserted && value < current) {
                cout << "Вставляем " << value << " перед " << current << endl;
                pushBack(sorted, value);
                inserted = true;
            }
            pushBack(sorted, current);
        }
        if (!inserted) {
            cout << "Вставляем " << value << " в конец очереди\n";
            pushBack(sorted, value);
        }
        cout << "Очередь после вставки: ";
        printQueue(sorted);
    }
    while (!isEmpty(sorted)) {
        pushBack(q, sorted.head->data);
        popFront(sorted);
    }
    cout << "\nИтоговая очередь: ";
    printQueue(q);
}

// Удвоение очереди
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

// Очистка очереди
void clearQueue(Queue& q) {
    while (!isEmpty(q))
        popFront(q);
}

// Ввод очереди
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
    insertAt(q, 15, 2);
    insertBefore(q, 20, 17);
    insertAfter(q, 30, 40);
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