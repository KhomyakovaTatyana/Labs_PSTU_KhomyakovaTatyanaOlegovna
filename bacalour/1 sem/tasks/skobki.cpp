#include <iostream>
#include <windows.h>
using namespace std;
struct Node{
    char data;
    Node* next;
};
struct Stack{
    Node* head = nullptr;
};
// Добавление элемента в стек
void Push(char data, Stack* MyNode) {
    Node* newNode = new Node;

    newNode->data = data;
    newNode->next = MyNode->head;

    MyNode->head = newNode;
}


//Удаление верхнего элемента 
void Pop(Stack* MyNode) {
    if (MyNode->head == nullptr) {
        return;
    }

    Node* temp = MyNode->head;
    MyNode->head = MyNode->head->next;

    delete temp;
}

// Очистка стека
void ClearStack(Stack* MyNode) {
    while (MyNode->head != nullptr) {
        Pop(MyNode);
    }
}

// Проверка соответствия скобок
bool CheckBrackets(string str) {
    Stack* MyNode = new Stack;
    MyNode->head = nullptr;

    bool valid = true;

    for (int i = 0; i < str.length(); i++) {
        char data = str[i];

        // Если открывающая скобка
        if (data == '(' || data == '[' || data == '{') {
            Push(data, MyNode);
        }

        // Если закрывающая скобка
        else if (data == ')' || data == ']' || data == '}') {

            if (MyNode->head == nullptr) {
                valid = false;
                break;
            }

            if ((data == ')' && MyNode->head->data == '(') ||
                (data == ']' && MyNode->head->data == '[') ||
                (data == '}' && MyNode->head->data == '{')) {

                Pop(MyNode);
            }
            else {
                valid = false;
                break;
            }
        }
        else {
            valid = false;
            break;
        }
    }

    // Итоговая проверка
    if (MyNode->head != nullptr) {
        valid = false;
    }

    ClearStack(MyNode);
    delete MyNode;

    return valid;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    string str;

    cout << "Введите строку со скобками: ";
    cin >> str;

    if (CheckBrackets(str)) {
        cout << "Все скобки расположены верно!";
    }
    else {
        cout << "Ошибка! Скобки расположены неверно.";
    }

    return 0;
}





