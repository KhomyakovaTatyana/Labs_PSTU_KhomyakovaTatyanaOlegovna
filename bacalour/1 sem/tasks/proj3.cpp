#include <iostream> 
#include <windows.h>
using namespace std;
int main(){
    SetConsoleOutputCP(CP_UTF8);
    const int n = 4;
    int matrix[n][n];
    cout << "Введите элементы массива: "<<endl;
    for (int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin >> matrix[i][j];
        }
    }
    for (int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(j>i && (i+j) < (n-1)) matrix[i][j] = 0;
            else matrix[i][j] = 1;
        }
    }
    cout << "Полученная матрица: "<<endl;
    for (int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}