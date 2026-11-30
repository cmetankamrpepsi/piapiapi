#include "utils.hpp"
#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace std;

int& nextObjectId() {
    static int nextId = 1;
    return nextId;
}

int generateId() { return nextObjectId()++; }

void reserveId(int id) {
    if (id >= nextObjectId()) nextObjectId() = id + 1;
}

void logAction(const string& action) {
    // Теперь cerr уже перенаправлен в файл, так что просто пишем туда
    cerr << action << '\n';
}

int get_int_Input(const string& prompt, int min_val, int max_val) {
    while (true) {
        cout << prompt << endl;
        string line;
        getline(cin, line);
        stringstream ss(line);
        int value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= min_val && value <= max_val) {
            cerr << value << endl;  // Логируем введённое значение
            return value;
        }
        cout << "Ошибка. Введите целое число от " << min_val << " до " << max_val << ".\n";
        cerr << "Ошибка ввода: " << line << endl;  // Логируем ошибку
    }
}

double get_double_Input(const string& prompt, double min_val, double max_val) {
    while (true) {
        cout << prompt << endl;
        string line;
        getline(cin, line);
        replace(line.begin(), line.end(), ',', '.');
        stringstream ss(line);
        double value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= min_val && value <= max_val) {
            cerr << value << endl;  // Логируем введённое значение
            return value;
        }
        cout << "Ошибка. Введите число от " << min_val << " до " << max_val << ".\n";
        cerr << "Ошибка ввода: " << line << endl;  // Логируем ошибку
    }
}

string get_string_Input(const string& prompt) {
    while (true) {
        cout << prompt;
        string str;
        getline(cin, str);
        if (!str.empty()) {
            cerr << str << endl;  // Логируем введённую строку
            return str;
        }
        cout << "Строка не может быть пустой.\n";
        cerr << "Ошибка ввода: пустая строка" << endl;
    }
}