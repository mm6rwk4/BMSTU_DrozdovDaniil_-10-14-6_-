#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");

    ifstream fin("lr1_in.txt");
    ofstream fout("lr1_out.txt");

    if (!fin || !fout) {
        cout << "Ошибка открытия файла" << endl;
        return 1;
    }

    long double a;
    fin >> a;

    long double z1 = 1 - 0.25L * sin(2 * a) * sin(2 * a) + cos(2 * a);
    long double z2 = cos(a) * cos(a)
                   + cos(a) * cos(a) * cos(a) * cos(a);

    fout << fixed << setprecision(6);
    fout << "a = " << a << endl;
    fout << "z1 = " << z1 << endl;
    fout << "z2 = " << z2 << endl;

    fin.close();
    fout.close();

    cout << "Результат записан в lr1_out.txt" << endl;
    return 0;
}