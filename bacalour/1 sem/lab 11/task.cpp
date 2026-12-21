#include <iostream>
#include <clocale>
using namespace std;
//Односвязный список
struct Node{
    int data;
    Node* next;
};
//Добавление в начало
void addBegin(Node*& head, int x){
    Node* p = new Node;
    p->data = x;
    p->next = head;
    head = p;
};
//Добавление в конец
void addEnd(Node*& head, int x){
    Node* p = new Node{x, nullptr};
    Node* q = head;
    if (head == nullptr){
        head = p; 
        return;
    }
    while (q->next != nullptr){
        q = q->next;
    }
    q->next = p;
}
//Добавление по индексу
void addIndex(Node*& head, int index, int x){
    if (index < 0) return;
    if (index == 0) {
        addBegin(head, x);
        return;
    }
    Node* q = head;
    for (int i = 0; i<index-1 && q!= nullptr; i++) q = q->next;
    Node*p = new Node{x, q->next};
    q->next = p;
}
//Добавление до заданного элемента
void addBefore(Node*& head, int target, int x){
    if (head == nullptr) return;
    if (head->data == target){
        addBegin(head, x);
    }
    Node* q = head;
    for (int i = 0; q->next->data != target; i++) q = q-> next;
    Node* p = new Node{x, q->next};
    q->next = p;
}
//Добавление после заданного элемента
void addAfter(Node*& head, int target, int x){
    if (head == nullptr) return;
    if (head->data == target){
        addEnd(head, x);
        return;
    }
    Node*q = head;
    while (q!=nullptr && q->data != target) q = q->next;
    Node*p = new Node{x, q->next};
    q->next = p;
}
//Удаление К элементов, начиная с заданного индекса
void deleteK(Node*& head, int index, int k){
    if (index < 0 || k < 0) return;
    Node* q = head;
    if(q == nullptr && k > 0) return;
    for (int i = 0; i < index; i ++){
        if(q==nullptr) return;
        q = q->next;
    }
    if (index == 0){
        for (int i = 0; i < index - 1; i++){
            Node*temp = head;
            head = head->next;
            delete temp;
        }
    }else{
        Node* prev = head;
        for (int i = 0; i<index-1; i++) prev = prev->next;
        for (int i = 0; i < k; i++){
            Node*temp = prev->next;
            prev->next = temp->next;
            delete temp;
        }
    }
}
//Добавление К элементов, начиная с заданного индекса
void addK(Node*& head, int index, int k){
    int x;
    for (int i = 0; i< k; i++){
        cout << "Введите элемент: ";
        cin >> x;
        addIndex(head, index+i, x);
    }
}
//Вывод списка
void printS(Node* head){
    Node* p = head;
    while (p!=nullptr){
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}
//Сортировка методом вставки по возрастанию
void sortS(Node*& head){
    //новая часть изначально пустая, добавляем по одному узлу
    Node*sorted = nullptr;
    Node* p = head;
    int step = 1;
    cout << "Сортировка вставками односвязного списка\n";
    cout << "Исходный список: ";
    printS(head);
    while(p!=nullptr){
        //p переставим в другой список, поэтому адрес следующего элемента надо знать заранее
        Node* next = p->next;
        Node*q = sorted;
        Node* prev = nullptr;
        cout << "\nШаг " << step++ << endl;
        cout << "Берем элемент: " << p->data << endl;
        //Ищем место для вставки элемента, идем по sorted пока числа не больше p
        while (q != nullptr && q ->data <= p->data){
            cout << p->data << " > " << q->data << " - переходим дальше\n";
            prev = q;
            q = q->next;
        }
        //Вставляем элемент в начало
        if (prev == nullptr){
            cout << "Вставляем " << p->data << " в начало списка\n"; 
            p->next = sorted;
            sorted = p;
        }
        //Вставляем элемент в середину или в конец
        else{
            cout << "Вставляем " << p->data << " после элемента " << prev->data << endl; 
            prev->next = p;
            p->next = q;
        }
        cout << "Список после вставки: ";
        printS(sorted);
        p = next;
    }
    //когда старый список кончился
    head = sorted;
    cout << "Итоговый список: ";
    printS(head);
}
//Удвоение списка
void doubleS(Node*& head){
    Node*q = head;
    if (head == nullptr) return;
    while (q->next != nullptr){
        q = q->next;
    }
    Node* p = head;
    while(p != q->next){
        addEnd(head, p->data);
        p = p->next;
    }
}
//Двусвязный список
struct DNode{
    int data;
    DNode* next;
    DNode* prev;
};
// Добавление в начало
void addBeginD(DNode*& head, DNode*& tail, int x) {
    DNode* p = new DNode;
    p->data = x;
    p->prev = nullptr;
    p->next = head;
    if (head != nullptr)
        head->prev = p;
    else
        tail = p;
    head = p;
}
// Добавление в конец
void addEndD(DNode*& head, DNode*& tail, int x) {
    DNode* p = new DNode;
    p->data = x;
    p->next = nullptr;
    p->prev = tail;
    if (tail != nullptr)
        tail->next = p;
    else
        head = p;
    tail = p;
}
// Добавление по индексу
void addIndexD(DNode*& head, DNode*& tail, int index, int x) {
    if (index < 0) return;
    if (index == 0) {
        addBeginD(head, tail, x);
        return;
    }
    DNode* q = head;
    for (int i = 0; i < index - 1 && q != NULL; i++)
        q = q->next;
    if (q == nullptr) return;
    if (q == tail) {
        addEndD(head, tail, x);
        return;
    }
    DNode* p = new DNode;
    p->data = x;
    p->next = q->next;
    p->prev = q;
    q->next->prev = p;
    q->next = p;
}
// Добавление перед элементом
void addBeforeD(DNode*& head, DNode*& tail, int target, int x) {
    DNode* q = head;
    while (q != nullptr && q->data != target)
        q = q->next;
    if (q == nullptr) return;
    if (q == head) {
        addBeginD(head, tail, x);
        return;
    }
    DNode* p = new DNode;
    p->data = x;
    p->next = q;
    p->prev = q->prev;
    q->prev->next = p;
    q->prev = p;
}
// Добавление после элемента
void addAfterD(DNode*& head, DNode*& tail, int target, int x) {
    DNode* q = head;
    while (q != nullptr && q->data != target)
        q = q->next;
    if (q == nullptr) return;
    if (q == tail) {
        addEndD(head, tail, x);
        return;
    }
    DNode* p = new DNode;
    p->data = x;
    p->next = q->next;
    p->prev = q;
    q->next->prev = p;
    q->next = p;
}
// Удаление K элементов с индекса
void deleteKD(DNode*& head, DNode*& tail, int index, int k) {
    if (index < 0 || k < 0) return;
    DNode* q = head;
    for (int i = 0; i < index; i++) {
        if (q == nullptr)
            return;
        q = q->next;
    }
    if (q == nullptr && k > 0) return;
    DNode* check = q;
    for (int i = 0; i < k; i++) {
        if (check == nullptr) return;
        check = check->next;
    }
    for (int i = 0; i < k; i++) {
        DNode* temp = q;
        q = q->next;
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
//Добавление К элементов с индекса
void addKD(DNode*& head, DNode*& tail, int index, int k) {
    int x;
    for (int i = 0; i < k; i++) {
        cout << "Введите элемент: ";
        cin >> x;
        addIndexD(head, tail, index + i, x);
    }
}
//Вывод списка
void printD(DNode* head) {
    DNode* q = head;
    while (q != NULL) {
        cout << q->data << " ";
        q = q->next;
    }
    cout << endl;

}
//Сортировка списка методом вставки
void sortD(DNode*& head, DNode*& tail) {
    if (head == nullptr) return;
    //Создаем указатель p, он указыввает на первый элемент неотсортированной части
    DNode* p = head->next;
    int step = 1;
    cout << "Сортировка вставками двусвязного списка\n";
    while (p != nullptr) {
        int y = p->data;
        cout << "\nШаг " << step++ << endl;
        cout << "Берем элемент: " << y << endl;
        //q идет влево от p уже от отсортированной части
        DNode* q = p->prev;
        //пока q существует и его значение больше y этот элемент сдвигается вправо
        while (q != nullptr && q->data > y) {
            cout << "Перемещаем " << q->data << " вправо вместо " << q->next->data << endl;
            q->next->data = q->data;
            cout << "После перемещения: ";
            printD(head);
            q = q->prev;
        }
        if (q == nullptr){
            head->data = y;
        }
        else{
            q->next->data = y;
        }
        cout << "Вставляем " << y << endl;
        cout << "Список после вставки: ";
        printD(head);
        p = p->next;
    }
    cout << "Итоговый список: ";
    printD(head);
}
//Удвоение списка
void doubleD(DNode*& head, DNode*& tail) {
    DNode*q = head;
    if (head == nullptr) return;
    while (q->next != nullptr){
        q = q->next;
    }
    DNode* p = head;
    while(p != q->next){
        DNode *newNode = new DNode;
        newNode->data = p->data;
        newNode->next = nullptr;
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
        p = p->next;
    }
}
//Удаление элемента с заданным номером
void deleteByNumber(DNode*& head, DNode*& tail, int number){
    if (number < 1 || head == nullptr) return;
    DNode* p = head;
    for (int i = 1; p != nullptr && i < number; i++){
        p = p->next;
    }
    if (p == nullptr){
        cout << "Такого номера нет\n";
        return;
    }
    if (p->prev != nullptr)
        p->prev->next = p->next;
    else
        head = p->next;
    if (p->next != nullptr)
        p->next->prev = p->prev;
    else
        tail = p->prev;
    delete p;
}
//Добавление k элементов перед и после заданного ключа
void addAroundKey(DNode*& head, DNode*& tail, int key, int k){
    // Ищем ключ
    DNode* p = head;
    while (p != nullptr && p->data != key){
        p = p->next;
    }
    if (p == nullptr){
        cout << "Ключ не найден\n";
        return;
    }
    // Вставляем k элементов перед ключом
    cout << "Введите " << k << " элементов перед ключом:\n";
    for (int i = 0; i < k; i++){
        int x;
        cin >> x;
        addBeforeD(head, tail, key, x);
    }
    // Заново находим ключ (после вставок указатель p мог сместиться)
    p = head;
    while (p != nullptr && p->data != key){
        p = p->next;
    }
    // Вставляем k элементов после ключа
    cout << "Введите " << k << " элементов после ключа:\n";
    for (int i = 0; i < k; i++){
        int x;
        cin >> x;
        addAfterD(head, tail, key, x);
    }
}
int main(){
    setlocale(LC_ALL, ".UTF8");
    Node* head = NULL;
    DNode* headD = NULL;
    DNode* tailD = NULL;

    int n, x, index, k, value;

    // Создание списков
    cout << "Введите количество элементов: ";
    cin >> n;

    cout << "Введите элементы:\n";
    for (int i = 0; i < n; i++) {
        cin >> x;
        addEnd(head, x);
        addEndD(headD, tailD, x);
    }

    cout << "\nИсходные списки:\n";
    printS(head);
    printD(headD);

    // Добавление в начало
    cout << "\nВведите элемент для добавления в начало: ";
    cin >> x;
    addBegin(head, x);
    addBeginD(headD, tailD, x);

    cout << "После добавления в начало:\n";
    printS(head);
    printD(headD);

    // Добавление в конец
    cout << "\nВведите элемент для добавления в конец: ";
    cin >> x;
    addEnd(head, x);
    addEndD(headD, tailD, x);

    cout << "После добавления в конец:\n";
    printS(head);
    printD(headD);

    // Добавление по индексу
    cout << "\nВведите индекс и элемент: ";
    cin >> index >> x;
    addIndex(head, index, x);
    addIndexD(headD, tailD, index, x);

    cout << "После добавления по индексу:\n";
    printS(head);
    printD(headD);

    // Добавление перед элементом
    cout << "\nВведите элемент, перед которым добавить, и новое значение: ";
    cin >> value >> x;
    addBefore(head, value, x);
    addBeforeD(headD, tailD, value, x);

    cout << "После добавления перед элементом:\n";
    printS(head);
    printD(headD);

    // Добавление после элемента
    cout << "\nВведите элемент, после которого добавить, и новое значение: ";
    cin >> value >> x;
    addAfter(head, value, x);
    addAfterD(headD, tailD, value, x);

    cout << "После добавления после элемента:\n";
    printS(head);
    printD(headD);

    // Удаление K элементов
    cout << "\nВведите индекс и количество удаляемых элементов K: ";
    cin >> index >> k;
    deleteK(head, index, k);
    deleteKD(headD, tailD, index, k);

    cout << "После удаления K элементов:\n";
    printS(head);
    printD(headD);

    // Добавление K элементов
    cout << "\nВведите индекс и количество добавляемых элементов K: ";
    cin >> index >> k;

    cout << "Введите " << k << " элементов:\n";
    for (int i = 0; i < k; i++) {
        cin >> x;
        addIndex(head, index + i, x);
        addIndexD(headD, tailD, index + i, x);
    }

    cout << "После добавления K элементов:\n";
    printS(head);
    printD(headD);

    // Сортировка по возрастанию
    sortS(head);
    sortD(headD, tailD);

    cout << "\nСортировка по возрастанию:\n";
    printS(head);
    printD(headD);

    // Удвоение списков
    doubleS(head);
    doubleD(headD, tailD);

    cout << "\nПосле удвоения:\n";
    printS(head);
    printD(headD);

    //Удаление элемента с заданным номером
    cout << "\nВведите номер удаляемого элемента: ";
    int number;
    cin >> number;
    deleteByNumber(headD, tailD, number);
    cout << "Двусвязный список после удаления элемента " << number << ":\n";
    printD(headD);

    //Добавление k элементов до и после заданного ключа
    cout << "\nВведите ключ, около которого добавляем элементы: ";
    int key;
    cin >> key;
    cout << "Введите количество элементов K: ";
    cin >> k;
    addAroundKey(headD, tailD, key, k);
    cout << "Двусвязный список после добавления элементов " << key << ":\n";
    printD(headD);

    return 0;
}

