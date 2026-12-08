#include <iostream>
using namespace std;

const int N = 8;
int arr[N][N]{};
int countSolutions = 0;

void show() {
    cout << "    a b c d e f g h\n";
    for (int i = 0; i < N; i++) {
        cout << " " << i + 1 << "  ";
        for (int j = 0; j < N; j++)
            cout << (arr[i][j] ? "♛ " : "· ");
        cout << "\n";
    }
}

bool check(int row, int col) {
    for (int i = 0; i < row; i++) if (arr[i][col]) return false;
    for (int i = 1; row-i >= 0 && col-i >= 0; i++) if (arr[row-i][col-i]) return false;
    for (int i = 1; row-i >= 0 && col+i < N; i++) if (arr[row-i][col+i]) return false;
    return true;
}

void game(int row) {
    if (row == N) {
        countSolutions++;
        cout << "=== Решение #" << countSolutions << " (первый ферзь на b1) ===\n";
        show();
        cout << "\n";
        return;
    }
    for (int col = 0; col < N; col++) {
        if (check(row, col)) {
            arr[row][col] = 1;
            game(row + 1);
            arr[row][col] = 0;
        }
    }
}

int main() {
    setlocale(LC_ALL, ".65001");

    // Фиксируем первого ферзя на b1 (строка 0, столбец 1)
    arr[0][1] = 1;

    // Ищем остальных начиная со строки 1
    game(1);

    cout << "Всего решений с ферзём на b1: " << countSolutions << "\n";
    return 0;
}