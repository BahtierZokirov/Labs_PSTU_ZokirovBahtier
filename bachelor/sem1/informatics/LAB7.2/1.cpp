
#include <iostream>
#include <cmath>
#include <clocale>
#include <iomanip>
using namespace std;

double Function(double x)
{
    return exp(x) - exp(-x) - 2;
}

double proizv(double x)
{
    return exp(x) + exp(-x);
}

// Метод итераций
double Iteration(double x, double eps)
{
    double x1;
    double lambda = -0.2;

    cout << "\nМетод итераций:\n";

    do
    {
        x1 = x + lambda * Function(x);
        x = x1;

        cout << "x = " << x1
            << "; F(x) = " << Function(x1) << endl;

    } while (fabs(Function(x1)) > eps);

    return x1;
}

// Метод Ньютона
double Newton(double x, double eps)
{
    double x1;

    cout << "\nМетод Ньютона:\n";

    do
    {
        x1 = x - Function(x) / proizv(x);
        x = x1;

        cout << "x = " << x1
            << "; F(x) = " << Function(x1) << endl;

    } while (fabs(Function(x1)) > eps);

    return x1;
}

// Метод половинного деления
double PolDel(double (*f)(double), double a, double b, double eps)
{
    double x;

    cout << "\nМетод половинного деления:\n";

    while (fabs(b - a) > eps)
    {
        x = (a + b) / 2;

        cout << "x = " << x
            << "; F(x) = " << f(x) << endl;

        if (f(a) * f(x) < 0)
            b = x;
        else
            a = x;
    }

    return (a + b) / 2;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << fixed << setprecision(6);

    double eps = 0.001;

    double kor1 = Iteration(0.5, eps);
    double kor2 = Newton(1, eps);
    double kor3 = PolDel(Function, 0, 1, eps);

    cout << "\nРезультаты:\n";
    cout << "Метод итераций: " << kor1 << endl;
    cout << "Метод Ньютона: " << kor2 << endl;
    cout << "Метод половинного деления: " << kor3 << endl;

    cout << "Точное значение: 0.881400" << endl;

    return 0;
}
