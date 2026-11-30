#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <limits>
#include <clocale>

using namespace std;

struct Student {
    char surname[60];
    char name[30];
    char patronymic[30];
    char phone[20];
    char group[20];
    int grades[3];
};

const char* FILE_NAME = "students.dat";
const char* TEMP_FILE = "temp.dat";

// Ввод одного студента
void inputStudent(Student& s) {
    cout << "Фамилия: ";
    cin.getline(s.surname, 30);

    cout << "Имя: ";
    cin.getline(s.name, 30);

    cout << "Отчество: ";
    cin.getline(s.patronymic, 30);

    cout << "Номер телефона: ";
    cin.getline(s.phone, 20);

    cout << "Группа: ";
    cin.getline(s.group, 20);

    cout << "Введите 3 оценки: ";
    for (int i = 0; i < 3; i++) {
        cin >> s.grades[i];
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Создание бинарного файла
void createFile() {
    ofstream fout(FILE_NAME, ios::binary | ios::trunc);

    if (!fout) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    int n;
    cout << "Количество студентов: ";
    cin >> n;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (n < 0) {
        cout << "Некорректное количество студентов!\n";
        return;
    }

    for (int i = 0; i < n; i++) {
        Student s;

        cout << "\nСтудент " << i + 1 << ":\n";
        inputStudent(s);

        if (!fout.write((char*)&s, sizeof(Student))) {
            cout << "Ошибка записи в файл!\n";
            return;
        }
    }

    fout.close();
    cout << "Файл успешно создан!\n";
}

// Вывод одного студента
void printStudent(Student s) {
    cout << "\nФамилия: " << s.surname;
    cout << "\nИмя: " << s.name;
    cout << "\nОтчество: " << s.patronymic;
    cout << "\nТелефон: " << s.phone;
    cout << "\nГруппа: " << s.group;

    cout << "\nОценки: ";
    for (int i = 0; i < 3; i++) {
        cout << s.grades[i] << " ";
    }

    cout << "\nСредний балл: "
         << (s.grades[0] + s.grades[1] + s.grades[2]) / 3.0;

    cout << "\n----------------------\n";
}

// Вывод содержимого файла
void printFile() {
    ifstream fin(FILE_NAME, ios::binary);

    if (!fin) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    Student s;
    int count = 0;

    while (fin.read((char*)&s, sizeof(Student))) {
        printStudent(s);
        count++;
    }

    if (!fin.eof()) {
        cout << "Ошибка чтения файла!\n";
    }

    if (count == 0) {
        cout << "Файл пуст.\n";
    }

    fin.close();
}

// Удаление студентов по группе и среднему баллу
void deleteStudents() {
    ifstream fin(FILE_NAME, ios::binary);

    if (!fin) {
        cout << "Ошибка открытия исходного файла!\n";
        return;
    }

    ofstream fout(TEMP_FILE, ios::binary | ios::trunc);

    if (!fout) {
        cout << "Ошибка создания временного файла!\n";
        fin.close();
        return;
    }

    char group[20];
    double average;
    int deleted = 0;

    cout << "Введите номер группы: ";
    cin.getline(group, 20);

    cout << "Введите минимальный средний балл: ";
    cin >> average;

    Student s;

    while (fin.read((char*)&s, sizeof(Student))) {
        double avg = (s.grades[0] + s.grades[1] +
                      s.grades[2]) / 3.0;

        if (strcmp(s.group, group) == 0 && avg < average) {
            deleted++;
        }
        else {
            if (!fout.write((char*)&s, sizeof(Student))) {
                cout << "Ошибка записи!\n";
                fin.close();
                fout.close();
                remove(TEMP_FILE);
                return;
            }
        }
    }

    bool readError = !fin.eof();

    fin.close();
    fout.close();

    if (readError || !fout) {
        cout << "Ошибка обработки файла!\n";
        remove(TEMP_FILE);
        return;
    }

    if (deleted == 0) {
        cout << "Подходящие студенты не найдены.\n";
        remove(TEMP_FILE);
        return;
    }

    if (remove(FILE_NAME) != 0 ||
        rename(TEMP_FILE, FILE_NAME) != 0) {
        cout << "Ошибка замены файла!\n";
        return;
    }

    cout << "Удалено студентов: " << deleted << endl;
}

// Добавление студента после указанной фамилии
void addStudent() {
    ifstream fin(FILE_NAME, ios::binary);

    if (!fin) {
        cout << "Ошибка открытия исходного файла!\n";
        return;
    }

    ofstream fout(TEMP_FILE, ios::binary | ios::trunc);

    if (!fout) {
        cout << "Ошибка создания временного файла!\n";
        fin.close();
        return;
    }

    char surname[60];

    cout << "После какой фамилии добавить студента? ";
    cin.getline(surname, 30);

    cout << "\nВведите данные нового студента:\n";
    Student newStudent;
    inputStudent(newStudent);

    Student s;
    bool found = false;

    while (fin.read((char*)&s, sizeof(Student))) {
        if (!fout.write((char*)&s, sizeof(Student))) {
            cout << "Ошибка записи!\n";
            fin.close();
            fout.close();
            remove(TEMP_FILE);
            return;
        }

        if (!found && strcmp(s.surname, surname) == 0) {
            if (!fout.write((char*)&newStudent, sizeof(Student))) {
                cout << "Ошибка записи!\n";
                fin.close();
                fout.close();
                remove(TEMP_FILE);
                return;
            }

            found = true;
        }
    }

    bool readError = !fin.eof();

    fin.close();
    fout.close();

    if (readError || !fout) {
        cout << "Ошибка обработки файла!\n";
        remove(TEMP_FILE);
        return;
    }

    if (!found) {
        cout << "Студент с такой фамилией не найден!\n";
        remove(TEMP_FILE);
        return;
    }

    if (remove(FILE_NAME) != 0 ||
        rename(TEMP_FILE, FILE_NAME) != 0) {
        cout << "Ошибка замены файла!\n";
        return;
    }

    cout << "Студент успешно добавлен!\n";
}

// Главная функция
int main() {
    setlocale(LC_ALL, ".UTF8");
    int choice;

    do {
        cout << "\n========== МЕНЮ ==========\n";
        cout << "1. Создать файл студентов\n";
        cout << "2. Вывести всех студентов\n";
        cout << "3. Удалить студентов по группе и среднему баллу\n";
        cout << "4. Добавить студента после указанной фамилии\n";
        cout << "0. Выход\n";
        cout << "Выберите операцию: ";

        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                createFile();
                break;

            case 2:
                printFile();
                break;

            case 3:
                deleteStudents();
                break;

            case 4:
                addStudent();
                break;

            case 0:
                cout << "Завершение программы.\n";
                break;

            default:
                cout << "Неверный пункт меню!\n";
        }

    } while (choice != 0);

    return 0;
}