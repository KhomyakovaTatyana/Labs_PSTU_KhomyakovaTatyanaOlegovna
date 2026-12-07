#include <iostream>
#include <clocale>
#include <cmath>
using namespace std;
//Функция
double F(double x){
    return exp(x) - exp(-x) - 2;
}
//Метод итераций
/*Чтобы найти лямбду нужно, чтобы выполнилось условие сходмости метода интеграций: |1+l*F'(x)| < 1(начальная формула f(x) = х + l*F'(x)), для сходимости достаточно, чтобы
модуль производной был меньше 1, чтобы новые приближения приближались к корню. Сначала нужно вычислить производную функции: F'(x) = exp(x) - exp(-x).
Т.к. дан отрезок [0, 1], то нужно подставить границы и найти значения производной в данных точках: 2<F'(x)<3.086. При раскрытии модуля
получается: -1 < 1+l*F'(x) < 1 => -2 < l*F'(x) < 0. Делим обе части на производную: -2/F'(x) < l < 0 => -2/3.086 < l < 0(чтобы условие
вып. на всем отрезке берем самое строгое ограничение) => -0.648 < l < 0. Для значения l можно выбрать любое значение из интервала. */
double Iteration(double(*func)(double), double x0, double lambda, double eps){
    double x1;
    int n = 0;
    cout << "Метод итерации:\n";
    //Используется цикл do-while, потому что неизвестно начальное условие остановки
    do{
        x1 = x0 + lambda * func(x0);
        cout << "x" << ++n << " = " << x1 <<endl;
        if (fabs(x1 - x0) <= eps){
            break;
        }
        x0 = x1;
    }while(true);
    return x1;
}
//Метод половинного деления
double HalfDivision(double(*func)(double), double a, double b, double eps){
    double c;
    int n = 0;
    cout << "Метод половинного деления:\n";
    while(b-a >= eps){
        c = (a+b)/2;
        cout << "x" << ++n << " = " << c << endl;
        //Если произведение меньше или равно 0, значит на отрезке [a, c] есть корень
        if (func(a) * func(c) <= 0){
            b = c;
        }else{
            a = c;
        }
    }
    return (a+b)/2;
}
int main(){
    setlocale(LC_ALL, ".UTF8");
    double a = 0;
    double b = 1;
    double eps = 0.001;
    double x0 = (a+b)/2;
    double lambda = -0.25;

    cout << "Уравнение: exp(x) - exp(-x) - 2 = 0" << endl;
    cout << "Отрезок: [0, 1]" << endl;
    cout << "Заданная точность: " << eps << endl;

    double root1 = Iteration(F, x0, lambda, eps);
    cout << "\nКорень методом итерации: "<<root1<< endl;
    double root2 = HalfDivision(F, a, b, eps);
    cout << "\nКорень методом половинного деления: "<<root2 << endl;
    cout << "Точное значение: 0.8814\n";
    return 0;
}