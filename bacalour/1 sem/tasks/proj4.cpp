#include <iostream> 
#include <windows.h>
using namespace std;
int main(){
    SetConsoleOutputCP(CP_UTF8);
    int matrix[200][200];
    int n;
    cout << "Введите размер матрицы: ";
    cin>>n;
    cout << "Введите элементы массива: ";
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin>>matrix[i][j];
        }
    }
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (i == j-n/2 || j == i-n/2 || i==n-j-1-n/2 || j==n-i-1-n/2 || (i+j==3*(n-1)/2)) matrix[i][j] = 1;
            else matrix[i][j]=0;
        }
    }
    cout << "Полученный массив: "<<endl;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cout << matrix[i][j];
        }
        cout << endl;
    }
    return 0;
}