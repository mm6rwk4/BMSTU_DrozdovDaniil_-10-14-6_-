#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    ifstream fin("lr4_in.txt");
    ofstream fout("lr4_out.txt");

    if (!fin || !fout) {
        cout << "Ошибка открытия файла" << endl;
        return 1;
    }

    int n;
    double a, b;
    fin >> n >> a >> b;

    if (a > b) {
        double t = a;
        a = b;
        b = t;
    }

    double mas[30];
    for (int i = 0; i < n; ++i)
        fin >> mas[i];

    fout << "Исходный массив:" << endl;
    for (int i = 0; i < n; ++i)
        fout << fixed << setprecision(3) << mas[i] << " ";
    fout << endl;

    // 1. Максимальный элемент массива
    double maxVal = mas[0];
    for (int i = 1; i < n; ++i)
        if (mas[i] > maxVal)
            maxVal = mas[i];

    // 2. Сумма до последнего положительного элемента
    int lastPos = -1;
    for (int i = 0; i < n; ++i)
        if (mas[i] > 0.0)
            lastPos = i;

    double sum = 0.0;
    if (lastPos > 0)
        for (int i = 0; i < lastPos; ++i)
            sum += mas[i];

    fout << "Максимальный элемент массива: "
         << fixed << setprecision(6) << maxVal << endl;
    fout << "Сумма элементов до последнего положительного: "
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

    fout << "Массив после сжатия:" << endl;
    for (int i = 0; i < n; ++i)
        fout << fixed << setprecision(3) << mas[i] << " ";
    fout << endl;

    fin.close();
    fout.close();

    cout << "Результат записан в lr4_out.txt" << endl;
    return 0;
}