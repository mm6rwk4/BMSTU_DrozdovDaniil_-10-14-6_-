#include <iostream>
#include <cmath>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");

    cout << "Лабораторная работа 1. Вариант 5" << endl;
    cout << "Введите значение угла alpha (в радианах): ";

    long double a, z1, z2;
    cin >> a;

    z1 = 1 - 0.25L * sin(2 * a) * sin(2 * a) + cos(2 * a);
    z2 = cos(a) * cos(a) + cos(a) * cos(a) * cos(a) * cos(a);

    cout << "Результат по формуле (1): z1 = " << z1 << endl;
    cout << "Результат по формуле (2): z2 = " << z2 << endl;

    return 0;
}