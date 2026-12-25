#include <iostream>
#include <iomanip>
#include <random>
#include <cmath>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Лабораторная работа 4. Одномерные массивы (вариант 5)" << endl;
    cout << "1) максимальный элемент массива;" << endl;
    cout << "2) сумма элементов, расположенных до последнего положительного элемента;" << endl;
    cout << "3) сжать массив, удалив элементы, модуль которых в интервале [a, b]." << endl << endl;

    int n;
    cout << "Элементов в массиве (5 <= N <= 30) N: ";
    cin >> n;
    if (n > 30) n = 30;
    if (n < 5) n = 5;

    double a, b;
    cout << "Граница интервала a: ";
    cin >> a;
    cout << "Граница интервала b: ";
    cin >> b;
    if (a > b) {
        double t = a;
        a = b;
        b = t;
    }

    const int MAX_N = 30;
    double mas[MAX_N];

    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dist(-5.0, 5.0);

    for (int i = 0; i < n; ++i)
        mas[i] = dist(gen);

    cout << "Исходный массив:" << endl;
    for (int i = 0; i < n; ++i)
        cout << fixed << setprecision(3) << mas[i] << " ";
    cout << endl;

    // 1. Максимальный элемент массива
    double maxVal = mas[0];
    for (int i = 1; i < n; ++i)
        if (mas[i] > maxVal)
            maxVal = mas[i];

    // 2. Последний положительный элемент и сумма до него
    int lastPos = -1;
    for (int i = 0; i < n; ++i)
        if (mas[i] > 0.0)
            lastPos = i;

    double sum = 0.0;
    if (lastPos > 0)
        for (int i = 0; i < lastPos; ++i)
            sum += mas[i];

    cout << "1) Максимальный элемент массива: "
         << fixed << setprecision(6) << maxVal << endl;
    cout << "2) Сумма элементов до последнего положительного: "
         << sum << endl;

    // 3. Сжатие массива
    int j = 0;
    for (int i = 0; i < n; ++i) {
        double m = fabs(mas[i]);
        if (!(m >= a && m <= b)) {
            mas[j] = mas[i];
            j++;
        }
    }
    for (int i = j; i < n; ++i)
        mas[i] = 0.0;

    cout << "3) Массив после сжатия:" << endl;
    for (int i = 0; i < n; ++i)
        cout << fixed << setprecision(3) << mas[i] << " ";
    cout << endl;

    return 0;
}