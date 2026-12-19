#include <iostream>
#include <cmath>
#include <clocale>
using namespace std;
double F(double x){
    return exp(x) - exp(-x) - 2;
}
double f(double x){
    return exp(x) + exp(-x);
}
//Метод Ньютона
double func1(double (*F)(double), double(*f)(double), double a, double b, double eps){
    double x0 = b;
    int n = 0;
    double x1;
    do{
        x1 = x0 - F(x0)/f(x0);
        cout << "x" << ++n << " = " << x1 << endl;
        if (fabs(x0 - x1) <= eps){
            break;
        }
        x0 = x1;
    }while(true);
    return x1; 
}
//Метод итераций
double Fi(double x){
    return log(exp(-x) + 2);
}
double func2(double (*Fi)(double), double a, double b, double eps){
    double x0 = a;
    int n = 0;
    double x1;
    do{
        x1 = Fi(x0);
        cout << "x" << ++n << " = " << x1 << endl;
        if (fabs(x0 - x1) <= eps){
            break;
        }
        x0 = x1;
    }while(true);
    return x1; 
}
//Метод релаксации
double Fr(double x){
    return x - 0.39*(exp(x) - exp(-x) - 2);
}
double func3(double (*Fr)(double), double a, double b, double eps){
    double x0 = a;
    int n = 0;
    double x1;
    do{
        x1 = Fr(x0);
        cout << "x" << ++n << " = " << x1 << endl;
        if (fabs(x0 - x1) <= eps){
            break;
        }
        x0 = x1;
    }while(true);
    return x1; 
}
double func4(double(*F)(double), double a, double b, double eps){
    double c;
    int n = 0;
    cout << "Метод половинного деления:\n";
    while(fabs(a-b) >= eps){
        c = (a+b)/2;
        cout << "x" << ++n << " = " << c << endl;
        //Если произведение меньше или равно 0, значит на отрезке [a, c] есть корень
        if (F(a) * F(c) <= 0){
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
    cout << "Метод касательных: " << endl;
    cout << "Корень методом касательных: " << func1(F, f, a, b, eps) << endl;
    cout << "Метод итераций: " << endl;
    cout << "Корень методом итераций: " << func2(Fi, a, b, eps) << endl;
    cout << "Метод релаксации: " << endl;
    cout << "Корень методом релаксации: " << func3(Fr, a, b, eps) << endl;
    cout << "Метод половинного деления: " << endl;
    cout << "Корень методом половинного деления: " << func4(F, a, b, eps);
    return 0;
}