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
    //Создание доп очереди для хранения отсортированных элементов
    Queue sorted;
    createQueue(sorted);
    //Запоминаем количество элементов в исходной очереди
    int n = q.size;
    int step = 1;
    cout << "\nСортировка вставками по возрастанию\n";
    cout << "Исходная очередь: ";
    printQueue(q);
    //Перебор всех элементов исходной очереди
    for (int i = 0; i < n; i++) {
        //Берем первый элемент исходной очереди
        int value = q.head->data;
        //Удалаляем взятый элемент из исходной очереди
        popFront(q);
        cout << "\n====================================\n";
        cout << "Шаг " << step++ << endl;
        cout << "Берём элемент: " << value << endl;
        //Создаем временную очередь для формирования нового порядка элементов
        Queue temp;
        createQueue(temp);
        //Запоминаем количесвто элементов в отсортированной очереди
        int oldSize = sorted.size;
        bool inserted = false;
        //Перебираем все элементы отсортированной очереди
        for (int j = 0; j < oldSize; j++) {
            //Получаем первый элемент отсортированной очереди
            int current = sorted.head->data;
            //Удаляем его из начала отсортированной части
            popFront(sorted);
            //Сравниваем текущий элемент с проверяемым
            cout << "\nСравниваем " << value
                 << " и " << current << endl;
            //Если текущий элемент меньше найденного, значит новый элемент нужно поставить перед ним
            if (!inserted && value < current) {
                cout << "Сдвигаем " << current
                     << " вправо.\n";
                //Добавляем новый элемент во временную очередь
                pushBack(temp, value);
                inserted = true;
                cout << "Вставляем " << value
                     << " перед " << current << endl;
            }
            //переносим проверяемый элемент во временную очередь, тем самым сохраняя порядок элементов
            pushBack(temp, current);
            cout << "Текущая часть очереди: ";
            printQueue(temp);
            //если новый элемент уже вставлен, показываем элементы, которые еще остались
            if (inserted) {
                cout << "Оставшиеся элементы: ";
                printQueue(sorted);
            }
        }
        //если место для вставки не найдено, переносим элемент в конец временной очереди
        if (!inserted) {
            cout << "\nЭлемент " << value
                 << " больше остальных или равен им.\n";
            cout << "Добавляем его в конец.\n";

            pushBack(temp, value);
        }
        while (!isEmpty(temp)) {
            int x = temp.head->data;
            popFront(temp);
            pushBack(sorted, x);
        }
        cout << "\nОчередь после вставки элемента "
             << value << ":\n";
        printQueue(sorted);
    }
    while (!isEmpty(sorted)) {
        int value = sorted.head->data;
        popFront(sorted);
        pushBack(q, value);
    }
    cout << "\n====================================\n";
    cout << "Итоговая отсортированная очередь:\n";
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

//Добавление элемента в начало очереди 
void insertFront(Queue& q, int data){
    Queue temp;
    createQueue(temp);
    while(!isEmpty(q)){
        int value = q.head->data;
        popFront(q);
        pushBack(temp, value);
    }
    pushBack(q, data);
    while(!isEmpty(temp)){
        int value = temp.head->data;
        popFront(temp);
        pushBack(q, value);
    }
    clearQueue(temp);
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

// Удаление элемента с заданным номером
void deleteByNumber(Queue& q, int number) {
    if (number < 1 || number > q.size) {
        cout << "Такого номера нет!\n";
        return;
    }
    int oldSize = q.size;
    for (int i = 1; i <= oldSize; i++) {
        int value = q.head->data;
        popFront(q);
        if (i != number) {
            pushBack(q, value);
        }
        else {
            cout << "Удаляем элемент: " << value << endl;
        }
    }
    cout << "Очередь после удаления: ";
    printQueue(q);
}

// Добавление K элементов перед и после заданного ключа
void addAroundKey(Queue& q, int key, int k) {
    if (k < 0) {
        cout << "Неверное количество элементов!\n";
        return;
    }
    Node* p = q.head;
    bool found = false;
    while (p != nullptr) {
        if (p->data == key) {
            found = true;
            break;
        }
        p = p->next;
    }
    if (!found) {
        cout << "Ключ не найден!\n";
        return;
    }
    int oldSize = q.size;
    bool inserted = false;
    for (int i = 0; i < oldSize; i++) {
        int value = q.head->data;
        popFront(q);
        if (value == key && !inserted) {
            cout << "Введите " << k
                 << " элементов перед ключом:\n";
            for (int j = 0; j < k; j++) {
                int x;
                cin >> x;
                pushBack(q, x);
            }
            pushBack(q, value);
            cout << "Введите " << k
                 << " элементов после ключа:\n";
            for (int j = 0; j < k; j++) {
                int x;
                cin >> x;
                pushBack(q, x);
            }
            inserted = true;
        }
        else {
            pushBack(q, value);
        }
    }
    cout << "Очередь после добавления элементов: ";
    printQueue(q);
}

int main() {
    setlocale(LC_ALL, ".UTF8");
    Queue q;
    createQueue(q);
    inputQueue(q);
    cout << "\nИсходная очередь:\n";
    printQueue(q);

    insertFront(q, 5);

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

    int number;
    cout << "\nВведите номер элемента для удаления: ";
    cin >> number;
    deleteByNumber(q, number);

    int key, k1;
    cout << "\nВведите ключ: ";
    cin >> key;
    cout << "Введите количество элементов: ";
    cin >> k1;
    addAroundKey(q, key, k1);

    clearQueue(q);
    cout << "\nПосле очистки:\n";
    printQueue(q);
    return 0;
}