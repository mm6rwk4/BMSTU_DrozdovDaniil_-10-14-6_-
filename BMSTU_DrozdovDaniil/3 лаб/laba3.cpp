#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");

    cout << "Лабораторная работа 3. Вариант 5" << endl;

    // ЗАДАНИЕ 1. Таблица значений функции, заданной графиком
    cout << endl << "ЗАДАНИЕ 1. Таблица значений функции" << endl;

    double x1, x2, dx;
    cout << "Введите Xнач: ";
    cin >> x1;
    cout << "Введите Xкон: ";
    cin >> x2;
    cout << "Введите шаг dx: ";
    cin >> dx;

    if (dx <= 0 || x1 > x2) {
        cout << "Ошибка: должно быть dx > 0 и Xнач <= Xкон" << endl;
    } else {
        cout << endl << setw(10) << "x" << setw(12) << "y" << endl;
        cout << "----------------------" << endl;

        double x = x1;
        double y;
        while (x <= x2 + 1e-9) {
            cout << fixed << setprecision(2) << setw(10) << x;
            if (x < -4 || x > 10) {
                cout << " функция не определена" << endl;
            } else {
                if (x < -2) {
                    y = x + 3;
                } else if (x < 4) {
                    y = -0.5 * x + 0.0;
                } else if (x < 6) {
                    y = -2;
                } else {
                    y = -2 + sqrt(4 - pow(x - 8, 2));
                }
                cout << setprecision(4) << setw(12) << y << endl;
            }
            x += dx;
        }
    }

    // ЗАДАНИЕ 2. Десять выстрелов по мишени
    cout << endl << "ЗАДАНИЕ 2. Стрельба по мишени" << endl;

    double R;
    cout << "Введите радиус R: ";
    cin >> R;

    if (R <= 0) {
        cout << "Ошибка: радиус должен быть положительным числом" << endl;
    } else {
        srand(time(0));
        for (int i = 1; i <= 10; i++) {
            double a = (rand() % 2001 - 1000) / 1000.0 * R; // a из [-R, R]
            double b = (rand() % 2001 - 1000) / 1000.0 * R; // b из [-R, R]

            bool c = (a * a + b * b) <= (R * R);
            bool c1 = (a >= 0) && (b >= 0);
            bool c2 = (a <= 0) && (b >= 0) && (b <= a + R);
            bool c3 = (a <= 0) && (b <= 0);

            cout << "Выстрел " << i << ": X=" << fixed << setprecision(2) << a;
            cout << " Y=" << b << " - ";
            if (c && (c1 || c2 || c3)) {
                cout << "Попадает" << endl;
            } else {
                cout << "Не попадает" << endl;
            }
        }
    }

    // ЗАДАНИЕ 3. Ряд для функции ln((1+x)/(1-x))
    cout << endl << "ЗАДАНИЕ 3. Ряд для ln((1+x)/(1-x))" << endl;

    double xn, xk, dxx, eps;
    cout << "Введите Xнач: ";
    cin >> xn;
    cout << "Введите Xкон: ";
    cin >> xk;
    cout << "Введите шаг dx: ";
    cin >> dxx;
    cout << "Введите точность eps: ";
    cin >> eps;

    if (dxx <= 0 || eps <= 0 || xn > xk) {
        cout << "Ошибка: должно быть dx > 0, eps > 0 и Xнач <= Xкон" << endl;
    } else {
        cout << endl << setw(10) << "x" << setw(14) << "y" << setw(8) << "n" << endl;
        cout << "------------------------------" << endl;

        double x = xn;
        while (x <= xk + 1e-9) {
            cout << fixed << setprecision(3) << setw(10) << x;
            if (fabs(x) >= 1) {
                cout << " ряд расходится (|x| >= 1)" << endl;
            } else {
                double a = x; // первый член ряда
                double sum = 0; // сумма членов ряда
                int n = 0; // количество просуммированных членов
                do {
                    sum += a;
                    a = a * x * x * (2 * n + 1) / (2 * n + 3); // рекуррентная формула
                    n++;
                } while (fabs(a) >= eps);

                cout << setprecision(6) << setw(14) << 2 * sum << setw(8) << n << endl;
            }
            x += dxx;
        }
    }

    return 0;
}