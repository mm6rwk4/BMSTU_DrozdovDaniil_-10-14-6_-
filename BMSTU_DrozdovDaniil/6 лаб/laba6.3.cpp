#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <clocale>
#include <cstdlib>

using namespace std;

typedef vector<vector<int>> Matrix;

int main() {
    setlocale(LC_ALL, "Russian");

    ifstream fin("lr5_in.txt");
    ofstream fout("lr5_out.txt");

    if (!fin || !fout) {
        cout << "Ошибка открытия файла" << endl;
        return 1;
    }

    int n;
    fin >> n;

    Matrix matr(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            fin >> matr[i][j];

    fout << "Исходная матрица:" << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j)
            fout << setw(5) << matr[i][j];
        fout << endl;
    }
    fout << endl;

    // 1. Сумма элементов в столбцах без отрицательных элементов
    fout << "Столбцы без отрицательных элементов:" << endl;
    int totalSum = 0;
    for (int j = 0; j < n; ++j) {
        bool hasNeg = false;
        for (int i = 0; i < n; ++i) {
            if (matr[i][j] < 0) {
                hasNeg = true;
                break;
            }
        }

        if (!hasNeg) {
            int colSum = 0;
            for (int i = 0; i < n; ++i)
                colSum += matr[i][j];
            totalSum += colSum;
            fout << " Столбец " << j + 1 << ": сумма = " << colSum << endl;
        }
    }
    fout << "Общая сумма = " << totalSum << endl << endl;

    // 2. Минимум среди сумм модулей диагоналей, параллельных побочной
    bool first = true;
    int minDiag = 0;

    for (int s = 0; s <= 2 * n - 2; ++s) {
        if (s == n - 1) continue; // сама побочная диагональ не учитывается

        int diagSum = 0;
        int iStart = (s - (n - 1) > 0) ? (s - (n - 1)) : 0;
        int iEnd = (s < n - 1) ? s : (n - 1);

        for (int i = iStart; i <= iEnd; ++i) {
            int j = s - i;
            diagSum += abs(matr[i][j]);
        }

        if (first) {
            minDiag = diagSum;
            first = false;
        } else if (diagSum < minDiag) {
            minDiag = diagSum;
        }
    }

    fout << "Минимум среди сумм модулей диагоналей, "
            "параллельных побочной = " << minDiag << endl;

    fin.close();
    fout.close();

    cout << "Результат записан в lr5_out.txt" << endl;
    return 0;
}