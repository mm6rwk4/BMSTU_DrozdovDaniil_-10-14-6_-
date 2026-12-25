#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <clocale>
#include <cstdlib>

using namespace std;

const int MAX_VALUE = 1000000;
const double PERCENT_SHUFFLE = 0.01;
const int RUNS_COUNT = 5;

// Сортировка выбором
template <typename T>
void selectionSort(vector<T>& a) {
    int n = static_cast<int>(a.size());
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[minIdx])
                minIdx = j;
        if (minIdx != i)
            swap(a[i], a[minIdx]);
    }
}

// Пузырьковая сортировка с флагом раннего выхода
template <typename T>
void bubbleSort(vector<T>& a) {
    int n = static_cast<int>(a.size());
    bool swapped = true;
    for (int pass = 0; swapped && pass < n - 1; ++pass) {
        swapped = false;
        for (int j = 0; j < n - 1 - pass; ++j)
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
    }
}

// Сортировка вставками
template <typename T>
void insertionSort(vector<T>& a) {
    int n = static_cast<int>(a.size());
    for (int i = 1; i < n; ++i) {
        T key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
    }
}

// Вариант 5: сортировка слиянием
template <typename T>
void mergeParts(vector<T>& a, vector<T>& tmp, int l, int mid, int r) {
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j])
            tmp[k++] = a[i++];
        else
            tmp[k++] = a[j++];
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (int p = l; p <= r; ++p)
        a[p] = tmp[p];
}

template <typename T>
void mergeSortImpl(vector<T>& a, vector<T>& tmp, int l, int r) {
    if (l >= r) return;
    int mid = l + (r - l) / 2;
    mergeSortImpl(a, tmp, l, mid);
    mergeSortImpl(a, tmp, mid + 1, r);
    mergeParts(a, tmp, l, mid, r);
}

template <typename T>
void mergeSort(vector<T>& a) {
    if (a.size() < 2) return;
    vector<T> tmp(a.size());
    mergeSortImpl(a, tmp, 0, static_cast<int>(a.size()) - 1);
}

template <typename T>
bool isSorted(const vector<T>& a) {
    for (size_t i = 1; i < a.size(); ++i)
        if (a[i - 1] > a[i])
            return false;
    return true;
}

vector<int> randomArray(int n, unsigned seed) {
    mt19937 gen(seed);
    uniform_int_distribution<int> dist(0, MAX_VALUE);
    vector<int> a(n);
    for (int& x : a)
        x = dist(gen);
    return a;
}

vector<int> almostSortedArray(int n, unsigned seed) {
    vector<int> a = randomArray(n, seed);
    insertionSort(a);
    mt19937 gen(seed + 1);
    uniform_int_distribution<int> dist(0, n - 1);
    int changes = static_cast<int>(n * PERCENT_SHUFFLE);
    for (int k = 0; k < changes; ++k)
        swap(a[dist(gen)], a[dist(gen)]);
    return a;
}

double timeSort(void (*sortFn)(vector<int>&), const vector<int>& src) {
    vector<int> a = src;
    auto t0 = chrono::steady_clock::now();
    sortFn(a);
    auto t1 = chrono::steady_clock::now();
    if (!isSorted(a)) {
        cerr << "Ошибка: массив не отсортирован!\n";
        exit(1);
    }
    return chrono::duration<double, milli>(t1 - t0).count();
}

void selectionInt(vector<int>& a) { selectionSort(a); }
void bubbleInt(vector<int>& a) { bubbleSort(a); }
void insertionInt(vector<int>& a) { insertionSort(a); }
void mergeInt(vector<int>& a) { mergeSort(a); }

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    const int sizes[] = {1000, 5000, 20000, 50000};

    cout << "Случайные массивы (среднее за 5 прогонов, мс):\n";
    cout << "N | selection | bubble | insertion | merge\n";
    for (int n : sizes) {
        vector<int> src = randomArray(n, 12345 + n);
        double t1 = 0, t2 = 0, t3 = 0, t4 = 0;
        for (int k = 0; k < RUNS_COUNT; ++k) {
            t1 += timeSort(selectionInt, src);
            t2 += timeSort(bubbleInt, src);
            t3 += timeSort(insertionInt, src);
            t4 += timeSort(mergeInt, src);
        }
        cout << n << " | " << t1 / RUNS_COUNT
             << " | " << t2 / RUNS_COUNT
             << " | " << t3 / RUNS_COUNT
             << " | " << t4 / RUNS_COUNT << "\n";
    }

    cout << "\nПочти отсортированные массивы (1% перестановок, мс):\n";
    cout << "N | selection | bubble | insertion | merge\n";
    for (int n : {1000, 5000, 20000}) {
        vector<int> src = almostSortedArray(n, 777 + n);
        double t1 = 0, t2 = 0, t3 = 0, t4 = 0;
        for (int k = 0; k < RUNS_COUNT; ++k) {
            t1 += timeSort(selectionInt, src);
            t2 += timeSort(bubbleInt, src);
            t3 += timeSort(insertionInt, src);
            t4 += timeSort(mergeInt, src);
        }
        cout << n << " | " << t1 / RUNS_COUNT
             << " | " << t2 / RUNS_COUNT
             << " | " << t3 / RUNS_COUNT
             << " | " << t4 / RUNS_COUNT << "\n";
    }

    // Проверка работы с типом double
    vector<double> d = {3.5, -1.2, 0.0, 2.7, -4.1, 1.0};
    selectionSort(d);
    cout << "\ndouble после selectionSort: ";
    for (double x : d) cout << x << " ";
    cout << "\nотсортирован: " << (isSorted(d) ? "да" : "нет") << "\n";

    return 0;
}