#include <iostream>
#include <cmath>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");

    cout << "Лабораторная работа 2. Вариант 5" << endl;

    // Задание 1. Вычисление значения функции, заданной графиком
    cout << endl << "Задание 1. Вычисление значения функции" << endl;

    double x, y;
    cout << "Введите параметр x: ";
    cin >> x;

    if (x < -4 || x > 10) {
        cout << "Функция не определена для заданного x" << endl;
    } else {
        if (x < -2) {
            y = x + 3;
        } else if (x < 4) {
            y = -0.5 * x + 0.0; // + 0.0 исключает вывод "-0" при x = 0
        } else if (x < 6) {
            y = -2;
        } else {
            y = -2 + sqrt(4 - pow(x - 8, 2));
        }
        cout << "Значение функции: y = " << y << endl;
    }

    // Задание 2. Попадание точки в область
    cout << endl << "Задание 2. Попадание точки в область" << endl;

    double R, a, b;
    cout << "Введите радиус R: ";
    cin >> R;

    if (R <= 0) {
        cout << "Радиус должен быть положительным числом" << endl;
    } else {
        cout << "Введите координаты точки X и Y: ";
        cin >> a >> b;

        bool c = (a * a + b * b) <= (R * R);
        bool c1 = (a >= 0) && (b >= 0);
        bool c2 = (a <= 0) && (b >= 0) && (b <= a + R);
        bool c3 = (a <= 0) && (b <= 0);

        cout << "Точка X=" << a << " Y=" << b;
        if (c && (c1 || c2 || c3)) {
            cout << " попадает в область." << endl;
        } else {
            cout << " не попадает в область." << endl;
        }
    }

    return 0;
}