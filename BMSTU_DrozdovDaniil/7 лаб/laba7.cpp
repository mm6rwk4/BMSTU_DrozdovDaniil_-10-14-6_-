#include <iostream>
#include <clocale>

using namespace std;

// Длина строки (без библиотечных функций)
int myStrLen(const char s[]) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

// Переворот строки с корректной обработкой UTF-8
void myReverse(char s[]) {
    int n = myStrLen(s);
    int i = 0, j = n - 1;
    while (i < j) {
        char t = s[i];
        s[i] = s[j];
        s[j] = t;
        ++i;
        --j;
    }

    // восстановление порядка байтов в двухбайтовых символах UTF-8
    for (int k = 0; k < n - 1; k++) {
        unsigned char c1 = s[k];
        unsigned char c2 = s[k + 1];
        if (c1 >= 128 && c2 >= 128) {
            s[k] = c2;
            s[k + 1] = c1;
            k++;
        }
    }
}

// Подсчёт слов (слово — последовательность непробельных символов)
int countWords(const char s[]) {
    int len = myStrLen(s);
    int words = 0, i = 0;
    while (i < len) {
        while (i < len && s[i] == ' ') ++i;
        if (i < len) ++words;
        while (i < len && s[i] != ' ') ++i;
    }
    return words;
}

// Подсчёт числа видимых символов UTF-8 в подстроке
int utf8CharCount(const char s[], int start, int len) {
    int cnt = 0;
    for (int i = 0; i < len; ++i) {
        unsigned char c = s[start + i];
        // байт, не являющийся продолжающим (10xxxxxx), начинает новый символ
        if ((c & 0xC0) != 0x80) cnt++;
    }
    return cnt;
}

// Вариант 5: найти самое длинное слово
void findLongestWord(const char s[]) {
    int n = myStrLen(s);
    int i = 0;
    int maxLen = 0;
    int maxStart = -1;

    while (i < n) {
        while (i < n && s[i] == ' ') ++i;
        if (i >= n) break;

        int start = i;
        while (i < n && s[i] != ' ') ++i;
        int len = i - start;

        if (len > maxLen) {
            maxLen = len;
            maxStart = start;
        }
    }

    if (maxLen == 0) {
        cout << "Слов в строке нет." << endl;
    } else {
        cout << "Самое длинное слово: ";
        for (int k = 0; k < maxLen; ++k) {
            cout << s[maxStart + k];
        }
        cout << endl;
        cout << "Его длина: " << utf8CharCount(s, maxStart, maxLen)
             << " символов (" << maxLen << " байт)" << endl;
    }
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    char s[256];
    cout << "Введите строку: ";
    cin.getline(s, 256);

    cout << "Длина строки: " << myStrLen(s) << '\n';
    cout << "Слов: " << countWords(s) << '\n';

    findLongestWord(s);

    myReverse(s);
    cout << "Перевёрнутая строка: " << s << '\n';

    return 0;
}