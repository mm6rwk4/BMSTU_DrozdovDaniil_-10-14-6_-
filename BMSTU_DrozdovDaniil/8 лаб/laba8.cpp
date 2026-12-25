#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>
#include <clocale>

using namespace std;

// ================= Задание 1 =================
long long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int digitSum(long long x) {
    if (x < 10) return static_cast<int>(x);
    return static_cast<int>(x % 10) + digitSum(x / 10);
}

// ================= Задание 2 =================
void hanoi(int n, int from, int to, int via, long long &moves) {
    if (n == 0) return;
    hanoi(n - 1, from, via, to, moves);
    cout << from << " -> " << to << "\n";
    ++moves;
    hanoi(n - 1, via, to, from, moves);
}

// ================= Задание 3 =================
int partitionLomuto(int *a, int l, int r) {
    int pivot = a[r];
    int i = l - 1;
    for (int j = l; j < r; ++j) {
        if (a[j] <= pivot) {
            ++i;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[r]);
    return i + 1;
}

void quickSort(int *a, int l, int r) {
    if (l >= r) return;
    int p = partitionLomuto(a, l, r);
    quickSort(a, l, p - 1);
    quickSort(a, p + 1, r);
}

void selectionSort(int *a, int n) {
    for (int i = 0; i < n - 1; ++i) {
        int mn = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[mn]) mn = j;
        swap(a[i], a[mn]);
    }
}

// ================= Задание 4* =================
void permute(string &s, int i) {
    if (i == static_cast<int>(s.size()) - 1) {
        cout << s << "\n";
        return;
    }
    for (int k = i; k < static_cast<int>(s.size()); ++k) {
        swap(s[i], s[k]);
        permute(s, i + 1);
        swap(s[i], s[k]);
    }
}

// ================= Задание 5* =================
long long fibNaive(int n) {
    if (n <= 2) return 1;
    return fibNaive(n - 1) + fibNaive(n - 2);
}

const int MEMO_SIZE = 55;
long long memo[MEMO_SIZE];

long long fibMemo(int n) {
    if (n <= 2) return 1;
    if (memo[n] != -1) return memo[n];
    memo[n] = fibMemo(n - 1) + fibMemo(n - 2);
    return memo[n];
}

// ================= Вариант 5 =================
int gcdRecursive(int a, int b) {
    if (b == 0) return a;
    return gcdRecursive(b, a % b);
}

long long lcmRecursive(int a, int b) {
    int g = gcdRecursive(a, b);
    return (static_cast<long long>(a) / g) * b;
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    int n;
    cout << "Задание 1. Введите n (n >= 0): ";
    if (!(cin >> n) || n < 0) {
        cout << "Некорректный ввод\n";
        return 1;
    }
    cout << "factorial(" << n << ") = " << factorial(n) << "\n";

    long long x;
    cout << "Введите натуральное число для суммы цифр: ";
    if (!(cin >> x) || x <= 0) {
        cout << "Некорректный ввод\n";
        return 1;
    }
    cout << "Сумма цифр: " << digitSum(x) << "\n\n";

    int h;
    cout << "Задание 2. Введите число дисков (n >= 1): ";
    if (!(cin >> h) || h < 1) {
        cout << "Некорректный ввод\n";
        return 1;
    }
    long long moves = 0;
    hanoi(h, 1, 3, 2, moves);
    long long expected = (1LL << h) - 1;
    cout << "Всего ходов: " << moves
         << " (ожидалось 2^n - 1 = " << expected << ")\n\n";

    cout << "Задание 3. Замеры времени сортировок:\n";
    mt19937 gen(42);
    uniform_int_distribution<int> dist(0, 1000000);
    for (int size : {1000, 5000, 20000}) {
        vector<int> a(size), b(size);
        for (int i = 0; i < size; ++i) {
            a[i] = dist(gen);
            b[i] = a[i];
        }

        auto t1 = chrono::high_resolution_clock::now();
        quickSort(a.data(), 0, size - 1);
        auto t2 = chrono::high_resolution_clock::now();

        auto t3 = chrono::high_resolution_clock::now();
        selectionSort(b.data(), size);
        auto t4 = chrono::high_resolution_clock::now();

        cout << "N=" << size
             << " quickSort="
             << chrono::duration<double, milli>(t2 - t1).count()
             << " ms, selectionSort="
             << chrono::duration<double, milli>(t4 - t3).count()
             << " ms\n";
    }
    cout << "\n";

    string str = "abc";
    cout << "Задание 4*. Перестановки строки \"" << str << "\":\n";
    permute(str, 0);
    cout << "\n";

    fill(begin(memo), end(memo), -1LL);
    cout << "Задание 5*. Fibonacci:\n";
    auto tf1 = chrono::high_resolution_clock::now();
    long long fNaive = fibNaive(35);
    auto tf2 = chrono::high_resolution_clock::now();
    long long fMemo = fibMemo(50);
    auto tf3 = chrono::high_resolution_clock::now();
    cout << "fibNaive(35) = " << fNaive << ", время: "
         << chrono::duration<double, milli>(tf2 - tf1).count() << " ms\n";
    cout << "fibMemo(50) = " << fMemo << ", время: "
         << chrono::duration<double, milli>(tf3 - tf2).count() << " ms\n\n";

    int a, b;
    cout << "Вариант 5. Введите два положительных целых числа a и b: ";
    if (!(cin >> a >> b) || a <= 0 || b <= 0) {
        cout << "Некорректный ввод\n";
        return 1;
    }
    cout << "НОД(" << a << ", " << b << ") = " << gcdRecursive(a, b) << "\n";
    cout << "НОК(" << a << ", " << b << ") = " << lcmRecursive(a, b) << "\n";

    return 0;
}