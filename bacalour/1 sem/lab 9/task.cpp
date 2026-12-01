#include <iostream>
#include <fstream>
#include <string>
#include <clocale>
using namespace std;

const string DELIMITERS = " \t\r\n,.;:!?()[]{}<>\"-";
const int MAXWORDS = 100;

// Разделяет строку на слова и записывает их в обычный массив.
int splitWords(const string& line, string words[]) {
    int count = 0;
    string word;

    for (char ch : line) {
        if (DELIMITERS.find(ch) != string::npos) {
            if (!word.empty() && count < MAXWORDS) {
                words[count] = word;
                count++;
                word.clear();
            }
        } else {
            word += ch;
        }
    }

    if (!word.empty() && count < MAXWORDS) {
        words[count] = word;
        count++;
    }

    return count;
}

// Подсчёт русских букв «А» и «а» в слове UTF-8.
int countA(const string& word) {
    int count = 0;

    for (size_t i = 0; i + 1 < word.size(); ++i) {
        unsigned char first = static_cast<unsigned char>(word[i]);
        unsigned char second = static_cast<unsigned char>(word[i + 1]);

        // А = D0 90, а = D0 B0 в UTF-8.
        if (first == 0xD0 && (second == 0x90 || second == 0xB0)) {
            count++;
            i++;
        }
    }

    return count;
}

// Проверяет, есть ли в строке хотя бы два одинаковых слова.
bool hasTwoIdenticalWords(const string& line) {
    string words[MAXWORDS];
    int count = splitWords(line, words);

    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (words[i] == words[j]) {
                return true;
            }
        }
    }

    return false;
}

void createFileF1() {
    ofstream out("F1.txt");

    if (!out.is_open()) {
        cout << "Ошибка создания F1.txt" << endl;
        return;
    }

    out << "ананас банан ананас сад\n";
    out << "Зелёные деревья растут возле реки\n";
    out << "астра кошка астра бабочка\n";
    out << "Сегодня хорошая солнечная погода\n";
    out << "данные анализ данные терпение\n";
    out << "Синий небосвод над городом\n";
    out << "А маленькая панда и панда\n";
    out << "Там вафли и вару\n";
    out << "банан хлеб банан ломтики\n";
    out << "Звёзды ярко светят ночью\n";

    out.close();
    cout << "Файл F1.txt создан." << endl;
}

void printFile(const string& fileName) {
    ifstream in(fileName);

    if (!in.is_open()) {
        cout << "Не удалось открыть " << fileName << endl;
        return;
    }

    string line;
    cout << "\nСодержимое файла " << fileName << ":\n";

    while (getline(in, line)) {
        cout << line << endl;
    }

    in.close();
}

void copySelectedLines() {
    ifstream in("F1.txt");
    ofstream out("F2.txt");

    if (!in.is_open() || !out.is_open()) {
        cout << "Ошибка открытия файлов." << endl;
        return;
    }

    string line;

    while (getline(in, line)) {
        if (hasTwoIdenticalWords(line)) {
            out << line << '\n';
        }
    }

    in.close();
    out.close();

    cout << "\nПодходящие строки скопированы в F2.txt." << endl;
}

void findWordWithMostA() {
    ifstream in("F2.txt");

    if (!in.is_open()) {
        cout << "Не удалось открыть F2.txt" << endl;
        return;
    }

    string line;
    int wordNumber = 0;
    int bestNumber = 0;
    int maxA = -1;

    while (getline(in, line)) {
        string words[MAXWORDS];
        int count = splitWords(line, words);

        for (int i = 0; i < count; i++) {
            wordNumber++;
            int amount = countA(words[i]);

            if (amount > maxA) {
                maxA = amount;
                bestNumber = wordNumber;
            }
        }
    }

    in.close();

    if (wordNumber == 0) {
        cout << "В файле F2.txt нет слов." << endl;
    } else {
        cout << "\nНомер слова с наибольшим количеством букв А/а: "
             << bestNumber << endl;
        cout << "Количество букв А/а: " << maxA << endl;
    }
}

int main() {
    setlocale(LC_ALL, ".UTF8");
    createFileF1();
    printFile("F1.txt");

    copySelectedLines();
    printFile("F2.txt");

    findWordWithMostA();

    return 0;
}