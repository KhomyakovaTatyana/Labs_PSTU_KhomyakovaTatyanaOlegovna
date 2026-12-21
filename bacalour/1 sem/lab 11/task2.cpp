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
bool isEmpty(const Stack& s) {
    return s.head == nullptr;
}

// Получение размера стека
int getSize(const Stack& s) {
    return s.size;
}

// Вывод стека
void printStack(const Stack& s) {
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
    Node* p = new Node{data, s.head};
    s.head = p;
    s.size++;
}

// Удаление верхнего элемента
void pop(Stack& s) {
    if (isEmpty(s))
        return;
    Node* p = s.head;
    s.head = s.head->next;
    delete p;
    s.size--;
}

// Ввод стека
void inputStack(Stack& s) {
    int n, data;
    cout << "Введите количество элементов: ";
    cin >> n;
    if (n < 0) {
        cout << "Количество не может быть отрицательным!\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        cout << "Введите элемент: ";
        cin >> data;
        push(s, data);
    }
}

// Поиск элемента
Node* findElement(const Stack& s, int data) {
    Node* p = s.head;
    while (p != nullptr) {
        if (p->data == data)
            return p;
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
    Stack temp;
    createStack(temp);
    for (int i = 0; i < index; i++) {
        push(temp, s.head->data);
        pop(s);
    }
    push(s, data);
    while (!isEmpty(temp)) {
        push(s, temp.head->data);
        pop(temp);
    }
}

// Вставка перед элементом
void insertBefore(Stack& s, int value, int data) {
    Stack temp;
    createStack(temp);
    while (!isEmpty(s) && s.head->data != value) {
        push(temp, s.head->data);
        pop(s);
    }
    if (isEmpty(s)) {
        cout << "Элемент не найден!" << endl;
    }
    else {
        push(s, data);
    }
    while (!isEmpty(temp)) {
        push(s, temp.head->data);
        pop(temp);
    }
}

// Вставка после элемента
void insertAfter(Stack& s, int value, int data) {
    Stack temp;
    createStack(temp);
    while (!isEmpty(s) && s.head->data != value) {
        push(temp, s.head->data);
        pop(s);
    }
    if (isEmpty(s)) {
        cout << "Элемент не найден!" << endl;
    }
    else {
        int x = s.head->data;
        pop(s);
        push(s, x);
        push(s, data);
    }
    while (!isEmpty(temp)) {
        push(s, temp.head->data);
        pop(temp);
    }
}

// Удаление по индексу
void deleteAt(Stack& s, int index) {
    if (index < 0 || index >= s.size) {
        cout << "Некорректный индекс!" << endl;
        return;
    }
    Stack temp;
    createStack(temp);
    for (int i = 0; i < index; i++) {
        push(temp, s.head->data);
        pop(s);
    }
    cout << "Удалён элемент: " << s.head->data << endl;
    pop(s);
    while (!isEmpty(temp)) {
        push(s, temp.head->data);
        pop(temp);
    }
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
    if (index + k > s.size)
        k = s.size - index;
    for (int i = 0; i < k; i++) {
        deleteAt(s, index);
        printStack(s);
    }
}

// Сортировка вставками по возрастанию
void sortAscending(Stack& s) {
    cout << "\nСортировка вставками по возрастанию:" << endl;
    //Создание отсортированного стека(воспомогательного стека)
    Stack sorted;
    createStack(sorted);
    int step = 1;
    //Берем элемент из исходного стека
    while (!isEmpty(s)) {
        int value = s.head->data;
        pop(s);
        cout << "\nШаг " << step++ << ": вставляем " << value << endl;
        //Создаем временный стек
        Stack temp;
        createStack(temp);
        //Сравниваем вставляемый элемент с верхним элементом sorted, если верхний элемент меньше value, вставляем его во временный стек
        while (!isEmpty(sorted) && sorted.head->data < value) {
            cout << "Сравниваем " << value << " и "
                 << sorted.head->data << endl;
            push(temp, sorted.head->data);
            pop(sorted);
        }
        push(sorted, value);
        while (!isEmpty(temp)) {
            push(sorted, temp.head->data);
            pop(temp);
        }
        cout << "Состояние стека:" << endl;
        printStack(sorted);
    }
    while (!isEmpty(sorted)) {
        push(s, sorted.head->data);
        pop(sorted);
    }
}

// Удвоение стека
void doubleStack(Stack& s) {
    if (isEmpty(s))
        return;
    Stack temp, copy;
    createStack(temp);
    createStack(copy);
    int oldSize = s.size;
    for (int i = 0; i < oldSize; i++) {
        push(temp, s.head->data);
        pop(s);
    }
    for (int i = 0; i < oldSize; i++) {
        int data = temp.head->data;
        pop(temp);
        push(s, data);
        push(copy, data);
    }
    while (!isEmpty(copy)) {
        push(s, copy.head->data);
        pop(copy);
    }
}

// Очистка стека
void clearStack(Stack& s) {
    while (!isEmpty(s)) {
        pop(s);
    }
}
// Удаление элемента с заданным номером
void deleteByNumber(Stack& s, int number) {
    if (number < 1 || isEmpty(s)) {
        cout << "Некорректный номер!\n";
        return;
    }
    // Создаём временный стек для сохранения верхних элементов
    Stack temp;
    createStack(temp);
    // Переносим элементы, расположенные выше удаляемого
    for (int i = 1; i < number; i++) {
        if (isEmpty(s)) {
            cout << "Такого номера нет!\n";
            // Возвращаем все элементы обратно
            while (!isEmpty(temp)) {
                push(s, temp.head->data);
                pop(temp);
            }
            return;
        }
        // Переносим верхний элемент во временный стек
        push(temp, s.head->data);
        pop(s);
    }
    // Проверяем наличие элемента с заданным номером
    if (isEmpty(s)) {
        cout << "Такого номера нет!\n";
    }
    else {
        // Выводим значение удаляемого элемента
        cout << "Удалён элемент: " << s.head->data << endl;
        // Удаляем верхний элемент
        pop(s);
    }
    // Возвращаем сохранённые элементы на исходный стек
    while (!isEmpty(temp)) {
        push(s, temp.head->data);
        pop(temp);
    }
    cout << "Стек после удаления:\n";
    printStack(s);
}
// Добавление K элементов перед и после заданного ключа
void addAroundKey(Stack& s, int key, int k) {
    if (k < 0) {
        cout << "Количество элементов не может быть отрицательным!\n";
        return;
    }
    // Создаём временный стек для сохранения элементов над ключом
    Stack temp;
    createStack(temp);
    // Ищем заданный ключ в стеке
    while (!isEmpty(s) && s.head->data != key) {
        // Переносим верхний элемент во временный стек
        push(temp, s.head->data);
        pop(s);
    }
    // Если ключ не найден, восстанавливаем исходный стек
    if (isEmpty(s)) {
        cout << "Ключ не найден!\n";
        while (!isEmpty(temp)) {
            push(s, temp.head->data);
            pop(temp);
        }
        return;
    }
    // Создаём массивы для сохранения вводимых элементов
    int* before = new int[k];
    int* after = new int[k];
    // Ввод элементов, которые нужно добавить перед ключом
    cout << "Введите " << k << " элементов перед ключом:\n";
    for (int i = 0; i < k; i++) {
        cin >> before[i];
    }
    // Ввод элементов, которые нужно добавить после ключа
    cout << "Введите " << k << " элементов после ключа:\n";
    for (int i = 0; i < k; i++) {
        cin >> after[i];
    }
    // Удаляем ключ с вершины, чтобы добавить элементы под ним
    int value = s.head->data;
    pop(s);
    // Добавляем элементы после ключа в обратном порядке
    for (int i = k - 1; i >= 0; i--) {
        push(s, after[i]);
    }
    // Возвращаем ключ на вершину добавленных элементов
    push(s, value);
    // Добавляем элементы перед ключом в обратном порядке, врезультате они окажутся над ключом в исходном порядке
    for (int i = k - 1; i >= 0; i--) {
        push(s, before[i]);
    }
    // Возвращаем элементы, которые первоначально находились над ключом
    while (!isEmpty(temp)) {
        push(s, temp.head->data);
        pop(temp);
    }
    delete[] before;
    delete[] after;

    cout << "\nСтек после добавления элементов:\n";
    printStack(s);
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
    cout << "\nПосле вставки перед заданным элементом:" << endl;
    printStack(s);

    insertAfter(s, 30, 40);
    cout << "\nПосле вставки после заданного элемента:" << endl;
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

    int number;
    cout << "\nВведите номер элемента для удаления: ";
    cin >> number;
    deleteByNumber(s, number);

    int key, k1;
    cout << "\nВведите ключ: ";
    cin >> key;
    cout << "Введите количество элементов K: ";
    cin >> k1;
    addAroundKey(s, key, k1);

    clearStack(s);
    cout << "\nСтек очищен." << endl;
    printStack(s);

    return 0;
}