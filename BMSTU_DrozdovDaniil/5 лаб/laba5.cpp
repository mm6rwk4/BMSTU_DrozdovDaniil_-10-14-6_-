#include <QCoreApplication>
#include <QTextStream>
#include <QRandomGenerator>
#include <QString>
#include <vector>
#include <cmath>
#include <cstdlib>

using Matrix = std::vector<std::vector<int>>;

Matrix MakeMatr(int n, int a, int b) {
    Matrix matr(n, std::vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            matr[i][j] = QRandomGenerator::global()->bounded(a, b);
    return matr;
}

void PrintMatr(const Matrix &matr, QTextStream &out) {
    int nRow = static_cast<int>(matr.size());
    int nCol = nRow > 0 ? static_cast<int>(matr[0].size()) : 0;
    for (int i = 0; i < nRow; ++i) {
        for (int j = 0; j < nCol; ++j)
            out << QString::asprintf("%5d ", matr[i][j]);
        out << '\n';
    }
    out << '\n';
}

int SumColsNoNeg(const Matrix &matr, QTextStream &out) {
    int nRow = static_cast<int>(matr.size());
    int nCol = nRow > 0 ? static_cast<int>(matr[0].size()) : 0;
    int totalSum = 0;

    for (int j = 0; j < nCol; ++j) {
        bool hasNeg = false;
        for (int i = 0; i < nRow; ++i) {
            if (matr[i][j] < 0) {
                hasNeg = true;
                break;
            }
        }
        if (!hasNeg) {
            int colSum = 0;
            for (int i = 0; i < nRow; ++i)
                colSum += matr[i][j];
            totalSum += colSum;
            out << QString("Столбец %1 не содержит отрицательных элементов, сумма = %2\n")
                       .arg(j + 1).arg(colSum);
        }
    }
    return totalSum;
}

int MinDiagModSum(const Matrix &matr) {
    int n = static_cast<int>(matr.size());
    if (n <= 0) return 0;

    bool first = true;
    int minSum = 0;

    // Диагонали, параллельные побочной: i + j = s, s != n - 1
    for (int s = 0; s <= 2 * n - 2; ++s) {
        if (s == n - 1) continue; // сама побочная диагональ не учитывается

        int diagSum = 0;
        int iStart = (s - (n - 1) > 0) ? (s - (n - 1)) : 0;
        int iEnd = (s < n - 1) ? s : (n - 1);

        for (int i = iStart; i <= iEnd; ++i) {
            int j = s - i;
            diagSum += std::abs(matr[i][j]);
        }

        if (first) {
            minSum = diagSum;
            first = false;
        } else if (diagSum < minSum) {
            minSum = diagSum;
        }
    }
    return minSum;
}

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    QTextStream in(stdin), out(stdout);

    out << "Введите размер матрицы (NxN): ";
    out.flush();
    int n = 0;
    in >> n;

    if (n <= 0) {
        out << "Некорректный размер матрицы.\n";
        return 1;
    }

    // Диапазон (-10; 10) для целых чисел: от -9 до 9 включительно
    Matrix myMatr = MakeMatr(n, -9, 10);

    out << "Исходная матрица:\n";
    PrintMatr(myMatr, out);

    out << "Результат пункта 1:\n";
    int sumNoNeg = SumColsNoNeg(myMatr, out);
    out << QString("Общая сумма элементов в столбцах без отрицательных элементов = %1\n\n")
               .arg(sumNoNeg);

    int minDiag = MinDiagModSum(myMatr);
    out << "Результат пункта 2:\n";
    out << QString("Минимум среди сумм модулей элементов диагоналей, параллельных побочной = %1\n")
               .arg(minDiag);

    return 0;
}