#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <chrono>

using namespace std;

bool letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool digit(char c) {
    return c >= '0' && c <= '9';
}

char lower(char c) {
    if (c >= 'A' && c <= 'Z')
        c = c - 'A' + 'a';
    return c;
}

int readWords(const string &s, string a[], string &res) {
    int n = (int)s.length();
    while (n > 0 && s[n - 1] == ' ')
        n--;
    if (n == 0 || s[n - 1] != '.')
        return 0;

    int i = 0, cnt = 0;
    while (i < n) {
        if (s[i] == ' ') {
            i++;
        } else if (letter(s[i]) || digit(s[i])) {
            if (cnt == 50)
                return 0;
            if (i > 0 && s[i - 1] == ' ' && res.length() > 0)
                res += ' ';

            string w;
            while (i < n && (letter(s[i]) || digit(s[i]))) {
                if (w.length() == 10)
                    return 0;
                w += s[i++];
            }
            a[cnt++] = w;

            if (w[0] >= 'a' && w[0] <= 'z') {
                w[0] = w[0] - 'a' + 'A';
                for (int j = 1; j < (int)w.length(); j++)
                    w[j] = lower(w[j]);
            }
            res += w;
        } else {
            int j = i;
            while (i < n && s[i] != ' ' && !letter(s[i]) && !digit(s[i])) {
                if (s[i] < '!' || s[i] > '~')
                    return 0;
                i++;
            }
            if (i - j >= 3 && s[j] == '.' && s[j + 1] == '.' && s[j + 2] == '.')
                res += "...";
            else if (i == n)
                res += '.';
            else
                res += s[j];
        }
    }
    return cnt;
}

bool greaterWord(const string &a, const string &b) {
    for (int i = 0; i < (int)a.length() && i < (int)b.length(); i++) {
        char x = lower(a[i]), y = lower(b[i]);
        if (x != y)
            return x > y;
    }
    return a.length() > b.length();
}

void showWords(string a[], int n) {
    cout << "3.1 В обратном порядке: ";
    for (int i = n - 1; i >= 0; i--)
        cout << a[i] << " ";
    cout << endl;

    string b[50];
    for (int i = 0; i < n; i++)
        b[i] = a[i];
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (greaterWord(b[j], b[j + 1])) {
                string temp = b[j];
                b[j] = b[j + 1];
                b[j + 1] = temp;
            }
        }
    }
    cout << "3.2 По алфавиту: ";
    for (int i = 0; i < n; i++)
        cout << b[i] << " ";
    cout << endl;

    string letters, numbers, mixed, repeat, first;
    for (int i = 0; i < n; i++) {
        int cnt[26] = {};
        int k = -1;
        bool hasDigit = false, flag = false;
        for (int j = 0; j < (int)a[i].length(); j++) {
            char c = lower(a[i][j]);
            if (digit(c)) {
                hasDigit = true;
            } else {
                int x = c - 'a';
                if (k == -1)
                    k = x;
                cnt[x]++;
                if (cnt[x] > 1)
                    flag = true;
            }
        }
        if (!hasDigit)
            letters += a[i] + " ";
        else if (k == -1)
            numbers += a[i] + " ";
        else
            mixed += a[i] + " ";

        if (flag)
            repeat += a[i] + " ";
        if (k != -1 && cnt[k] > 1)
            first += a[i] + " ";
    }
    cout << "3.3 Без цифр: " << (letters.length() ? letters : "нет") << endl;
    cout << "3.4 Есть одинаковые буквы: " << (repeat.length() ? repeat : "нет") << endl;
    cout << "3.5 Первая буква повторяется: " << (first.length() ? first : "нет") << endl;
    cout << "3.6 Буквы, цифры, смешанные слова: " << letters << numbers << mixed << endl;
}

void changeWords(string a[], int n) {
    cout << "4.1 С прописной буквы: ";
    for (int i = 0; i < n; i++) {
        string w = a[i];
        for (int j = 0; j < (int)w.length(); j++) {
            if (letter(w[j])) {
                if (w[j] >= 'a' && w[j] <= 'z')
                    w[j] = w[j] - 'a' + 'A';
                break;
            }
        }
        cout << w << " ";
    }
    cout << endl;

    cout << "4.2 Длины слов: ";
    for (int i = 0; i < n; i++)
        cout << a[i] << "(" << a[i].length() << ") ";
    cout << endl;

    string s;
    cout << "4.3 Введите символы для удаления: ";
    getline(cin, s);
    cout << "После удаления: ";
    for (int i = 0; i < n; i++) {
        string w;
        for (int j = 0; j < (int)a[i].length(); j++) {
            bool flag = false;
            for (int k = 0; k < (int)s.length(); k++) {
                if (a[i][j] == s[k]) {
                    flag = true;
                    break;
                }
            }
            if (!flag)
                w += a[i][j];
        }
        if (w.length() > 0)
            cout << w << " ";
    }
    cout << endl;

    cout << "4.4 Замена цифр от 1 до 9: ";
    for (int i = 0; i < n; i++) {
        string w = a[i];
        for (int j = 0; j < (int)w.length(); j++)
            if (w[j] >= '1' && w[j] <= '9')
                w[j] = 'a' + (w[j] - '1');
        cout << w << " ";
    }
    cout << endl;

    cout << "4.5 Цифры в конце слов: ";
    for (int i = 0; i < n; i++) {
        string x, y;
        for (int j = 0; j < (int)a[i].length(); j++) {
            if (digit(a[i][j]))
                y += a[i][j];
            else
                x += a[i][j];
        }
        cout << x << y << " ";
    }
    cout << endl;

    cout << "4.6 Слова по вертикали" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < (int)a[i].length(); j++)
            cout << a[i][j] << endl;
        cout << endl;
    }

    int m = 2;
    if (n % 3 == 0)
        m = 3;
    cout << "4.7 Вывод в " << m << " колонки" << endl;
    for (int i = 0; i < n; i++) {
        cout << setw(12) << a[i];
        if ((i + 1) % m == 0 || i == n - 1)
            cout << endl;
    }
}

int linear(const string &s, const string &t, int pos[]) {
    int n = (int)s.length(), m = (int)t.length();
    int cnt = 0;
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && s[i + j] == t[j])
            j++;
        if (j == m)
            pos[cnt++] = i;
    }
    return cnt;
}

int kmp(const string &s, const string &t, int pos[], int p[]) {
    int n = (int)s.length(), m = (int)t.length();
    p[0] = 0;
    int j = 0;
    for (int i = 1; i < m; i++) {
        while (j > 0 && t[i] != t[j])
            j = p[j - 1];
        if (t[i] == t[j])
            j++;
        p[i] = j;
    }

    int cnt = 0;
    j = 0;
    for (int i = 0; i < n; i++) {
        while (j > 0 && s[i] != t[j])
            j = p[j - 1];
        if (s[i] == t[j])
            j++;
        if (j == m) {
            pos[cnt++] = i - m + 1;
            j = p[j - 1]; // Учитываем пересекающиеся вхождения.
        }
    }
    return cnt;
}

int boyerMoore(const string &s, const string &t, int pos[], int good[]) {
    int n = (int)s.length(), m = (int)t.length();
    int last[256];
    for (int i = 0; i < 256; i++)
        last[i] = -1;
    for (int i = 0; i < m; i++)
        last[(unsigned char)t[i]] = i;

    // Для каждого суффикса оставляем самый маленький подходящий сдвиг.
    for (int k = m; k >= 1; k--) {
        int j = m - 1;
        while (j >= k && t[j] == t[j - k])
            j--;
        if (j < k) {
            for (int i = 0; i <= k; i++)
                good[i] = k;
        } else {
            good[j + 1] = k;
        }
    }

    int cnt = 0, i = 0;
    while (i <= n - m) {
        int j = m - 1;
        while (j >= 0 && s[i + j] == t[j])
            j--;
        if (j < 0) {
            pos[cnt++] = i;
            i += good[0];
        } else {
            int k = j - last[(unsigned char)s[i + j]];
            if (k < good[j + 1])
                k = good[j + 1];
            i += k;
        }
    }
    return cnt;
}

const string names[3] = {"Линейный", "КМП", "Бойер-Мур"};

int compareSearch(const string &s, const string &t, bool show) {
    int n = (int)s.length(), m = (int)t.length();
    int *pos = new int[n];
    int *ref = new int[n];
    int *p = new int[m + 1];
    int cnt1 = 0;
    bool same = true;
    double tm[3];
    int best = 0;

    for (int i = 0; i < 3; i++) {
        int cnt = 0;
        auto start = chrono::steady_clock::now();
        for (int k = 0; k < 1000; k++) {
            if (i == 0)
                cnt = linear(s, t, pos);
            else if (i == 1)
                cnt = kmp(s, t, pos, p);
            else
                cnt = boyerMoore(s, t, pos, p);
        }
        auto finish = chrono::steady_clock::now();
        tm[i] = chrono::duration_cast<chrono::nanoseconds>(finish - start).count() / 1000.0;
        if (tm[i] < tm[best])
            best = i;

        if (i == 0) {
            cnt1 = cnt;
            for (int j = 0; j < cnt; j++)
                ref[j] = pos[j];
        } else if (cnt != cnt1) {
            same = false;
        } else {
            for (int j = 0; j < cnt; j++)
                if (pos[j] != ref[j])
                    same = false;
        }

        if (show) {
            cout << names[i] << ":";
            if (cnt == 0)
                cout << " нет вхождений";
            for (int j = 0; j < cnt; j++)
                cout << " " << pos[j] + 1;
            cout << " (" << tm[i] << " нс)" << endl;
        }
    }
    delete[] pos;
    delete[] ref;
    delete[] p;

    if (!show)
        cout << setw(5) << n << setw(5) << m << setw(12) << tm[0]
             << setw(12) << tm[1] << setw(12) << tm[2] << "    ";
    if (!same) {
        cout << "Позиции не совпали" << endl;
        return -1;
    }
    if (show)
        cout << "Позиции совпали. Быстрее всех в этом замере — ";
    cout << names[best] << endl;
    return best;
}

void report() {
    cout << "Слова собираются по символам до пробела или знака препинания." << endl;
    cout << "Для сортировки соседние слова сравниваются и меняются местами." << endl;
    cout << "Повторы букв определяются по числу появлений каждой буквы." << endl;
    cout << "Для проверки палиндрома буквы и цифры сравниваются с двух концов" << endl;
    cout << "без учёта регистра." << endl;
    cout << "Линейный поиск проверяет образец с каждой возможной позиции." << endl;
    cout << "КМП по префикс-функции определяет, какая часть образца уже совпала." << endl;
    cout << "Алгоритм Бойера-Мура сравнивает символы справа налево и выбирает" << endl;
    cout << "больший из сдвигов по плохому символу и хорошему суффиксу." << endl;
    cout << "Текст состоит из 1, 10 или 50 слов abacaba с точкой в конце." << endl;
    cout << "Ищем a, aba и abacaba. n — длина текста, m — длина образца." << endl;
    cout << "Среднее время в нс за 1000 запусков с учётом подготовки таблиц" << endl;
    cout << "    n    m    Линейный         КМП   Бойер-Мур    Быстрее всех" << endl;

    string s, t[3] = {"a", "aba", "abacaba"};
    int wins[3] = {};
    for (int i = 1; i <= 50; i++) {
        if (i > 1)
            s += ' ';
        s += "abacaba";
        if (i == 1 || i == 10 || i == 50) {
            for (int j = 0; j < 3; j++) {
                int k = compareSearch(s + ".", t[j], false);
                if (k == -1)
                    return;
                wins[k]++;
            }
        }
    }
    cout << "Во всех 9 опытах позиции совпали." << endl;
    cout << "Число опытов с наименьшим временем" << endl;
    for (int i = 0; i < 3; i++)
        cout << names[i] << " — " << wins[i] << endl;
    if (wins[0] < 9 && wins[1] < 9 && wins[2] < 9)
        cout << "При разных длинах текста и образца быстрее оказались разные алгоритмы." << endl;
    else
        cout << "На этих данных один алгоритм оказался быстрее во всех опытах." << endl;
}

bool palindrome(const string &s) {
    string t;
    for (int i = 0; i < (int)s.length(); i++)
        if (letter(s[i]) || digit(s[i]))
            t += lower(s[i]);

    int n = (int)t.length();
    for (int i = 0; i < n / 2; i++)
        if (t[i] != t[n - 1 - i])
            return false;
    return n > 0;
}

int main() {
    string s, a[50];
    int n = 0, k;
    cout << fixed << setprecision(1);
    while (true) {
        cout << endl << "1. Ввод с клавиатуры" << endl;
        cout << "2. Ввод из файла" << endl;
        cout << "3. Выборка слов" << endl;
        cout << "4. Преобразование слов" << endl;
        cout << "5. Поиск в исходной строке" << endl;
        cout << "6. Краткий отчёт и сравнение времени поиска" << endl;
        cout << "7. Проверка палиндрома" << endl;
        cout << "0. Выход" << endl;
        cout << "Ваш выбор: ";
        if (!(cin >> k) || k == 0)
            break;
        string line;
        getline(cin, line);

        if (k == 1 || k == 2) {
            if (k == 1) {
                cout << "Введите от 1 до 50 слов с точкой в конце: ";
                getline(cin, s);
            } else {
                cout << "Имя файла: ";
                getline(cin, line);
                ifstream f(line);
                if (!f) {
                    cout << "Не удалось открыть файл" << endl;
                    continue;
                }
                s = "";
                while (getline(f, line)) {
                    if (s.length() > 0)
                        s += ' ';
                    for (int i = 0; i < (int)line.length(); i++)
                        if (line[i] != '\r')
                            s += line[i];
                }
            }
            for (int i = 0; i < (int)s.length(); i++)
                if (s[i] == '\t')
                    s[i] = ' ';

            string res;
            n = readWords(s, a, res);
            if (n == 0) {
                cout << "Нужно от 1 до 50 слов и точка в конце." << endl;
                cout << "В слове от 1 до 10 латинских букв или цифр." << endl;
            } else {
                cout << "Исходная строка: " << s << endl;
                cout << "После редактирования: " << res << endl;
                cout << "Количество слов: " << n << endl;
            }
        } else if (k == 6) {
            report();
        } else if (k == 7) {
            cout << "Введите фразу на латинице: ";
            getline(cin, line);
            if (palindrome(line))
                cout << "Палиндром (true)" << endl;
            else
                cout << "Не палиндром (false)" << endl;
        } else if (k < 3 || k > 5) {
            cout << "Нет такого пункта" << endl;
        } else if (n == 0) {
            cout << "Сначала введите текст" << endl;
        } else if (k == 3) {
            showWords(a, n);
        } else if (k == 4) {
            changeWords(a, n);
        } else {
            cout << "Введите подстроку с учётом регистра: ";
            getline(cin, line);
            if (line.length() == 0) {
                cout << "Пустая подстрока" << endl;
                continue;
            }
            if (line.length() > s.length()) {
                cout << "Подстрока длиннее текста. Вхождений нет." << endl;
                continue;
            }
            cout << "Позиции с 1 и среднее время за 1000 запусков" << endl;
            compareSearch(s, line, true);
        }
    }
    return 0;
}
