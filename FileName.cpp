#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

typedef double (*uf)(double, double, int&);

void tabl(double, double, double, double, uf);
double y(double, double, int&);
double s(double, double, int&);

int main() {
    cout << setw(10) << "x" << setw(15) << "Y(x)" << setw(10) << "k" << endl;
    tabl(0.1, 0.9, 0.1, 0.00001, y);

    cout << endl;

    cout << setw(10) << "x" << setw(15) << "S(x)" << setw(10) << "k" << endl;
    tabl(0.1, 0.9, 0.1, 0.00001, s);

    return 0;
}

void tabl(double a, double b, double h, double eps, uf fun) {
    int k = 0;
    double sum;

    for (double x = a; x < b + h / 2; x += h) {
        sum = fun(x, eps, k);
        cout << setw(10) << fixed << setprecision(3) << x
            << setw(15) << fixed << setprecision(6) << sum
            << setw(10) << k << endl;
    }
}

double y(double x, double eps, int& k) {
    k = 0;
    if (fabs(x) < eps) {
        return 1.0;
    }
    return sin(x) / x;
}

double s(double x, double eps, int& k) {
    double a = 1.0;
    double c = 1.0;
    double sum = a;

    k = 1;

    while (fabs(c) > eps) {
        double factorial = 1.0;
        for (int i = 1; i <= 2 * k + 1; i++) {
            factorial *= i;
        }

        c = pow(-1, k) * pow(x, 2 * k) / factorial;

        sum += c;

        k++;

        if (k > 100) {
            break;
        }
    }

    return sum;
}