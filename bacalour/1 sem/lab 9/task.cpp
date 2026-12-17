#include <iostream>
#include <fstream>
#include <string>
#include <clocale>
using namespace std;
const string DELIMITERS = " \t\r\n,.;:!?()[]{}<>\"-";
// Проверка, является ли символ разделителем
bool isDelimiter(char ch) {
    return DELIMITERS.find(ch) != string::npos;
}
// Проверяет наличие двух одинаковых слов в строке
bool hasTwoIdenticalWords(string line) {
    string word1, word2;
    size_t i = 0, j, k;
    while (i < line.length()) {
        while (i < line.length() && isDelimiter(line[i]))
            i++;
        j = i;
        while (j < line.length() && !isDelimiter(line[j]))
            j++;
        word1 = line.substr(i, j - i);
        if (!word1.empty()) {
            k = j;
            while (k < line.length()) {
                while (k < line.length() && isDelimiter(line[k]))
                    k++;
                size_t m = k;
                while (m < line.length() && !isDelimiter(line[m]))
                    m++;
                word2 = line.substr(k, m - k);
                if (!word2.empty() && word1 == word2)
                    return true;
                k = m;
            }
        }
        i = j;
    }
    return false;
}
// Подсчитывает буквы А и а
int countA(string word) {
    int count = 0;
    for (size_t i = 0; i + 1 < word.length(); i++) {
        unsigned char a = word[i];
        unsigned char b = word[i + 1];

        if (a == 0xD0 && (b == 0x90 || b == 0xB0)) {
            count++;
            i++;
        }
    }
    return count;
}
// Создание файла F1
void createFile() {
    ofstream out("F1.txt");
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
// Выводит содержимое файла
void printFile(string name) {
    ifstream in(name);
    string line;
    cout << "\nСодержимое файла " << name << ":\n";

    while (getline(in, line)) {
        cout << line << endl;
    }
    in.close();
}
// Копирует строки с повторяющимися словами
void copyLines() {
    ifstream in("F1.txt");
    ofstream out("F2.txt");
    string line;
    while (getline(in, line)) {
        if (hasTwoIdenticalWords(line)) {
            out << line << endl;
        }
    }
    in.close();
    out.close();
    cout << "\nСтроки скопированы в F2.txt." << endl;
}

// Находит слово с наибольшим количеством букв А и а
void findWord() {
    ifstream in("F2.txt");
    string line, word;
    int number = 0;
    int bestNumber = 0;
    int maxA = -1;
    while (getline(in, line)) {
        word.clear();
        for (size_t i = 0; i <= line.length(); i++) {
            char ch = (i < line.length()) ? line[i] : ' ';
            if (isDelimiter(ch)) {
                if (!word.empty()) {
                    number++;
                    int amount = countA(word);
                    if (amount > maxA) {
                        maxA = amount;
                        bestNumber = number;
                    }
                    word.clear();
                }
            } else {
                word += ch;
            }
        }
    }
    in.close();
    if (number == 0) {
        cout << "В файле нет слов." << endl;
    } else {
        cout << "\nНомер слова с наибольшим количеством букв А/а: "
             << bestNumber << endl;

        cout << "Количество букв А/а: " << maxA << endl;
    }
}
int main() {
    setlocale(LC_ALL, ".UTF8");
    createFile();
    printFile("F1.txt");
    copyLines();
    printFile("F2.txt");
    findWord();
    return 0;
}