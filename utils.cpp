#include "utils.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <filesystem>
#include <chrono>
#include <ctime>

using namespace std;

ofstream g_logFile;

void initLogFile() {
    filesystem::create_directories("logs");
    auto now = chrono::system_clock::now();
    time_t timeNow = chrono::system_clock::to_time_t(now);
    tm localTime;
    localtime_s(&localTime, &timeNow);
    char timeBuffer[64];
    strftime(timeBuffer, sizeof(timeBuffer), "%d_%m_%Y_%H_%M_%S", &localTime);
    g_logFile.open("logs/log_" + string(timeBuffer) + ".txt");
}

int& nextObjectId() {
    static int nextId = 1;
    return nextId;
}

int generateId() { return nextObjectId()++; }

void reserveId(int id) {
    if (id >= nextObjectId()) nextObjectId() = id + 1;
}

int get_int_Input(const string& prompt, int min_val, int max_val) {
    while (true) {
        cout << prompt << endl;
        string line;
        getline(cin, line);
        if (g_logFile.is_open()) g_logFile << line << endl;
        stringstream ss(line);
        int value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= min_val && value <= max_val) {
            return value;
        }
        cout << "Ошибка. Введите целое число от " << min_val << " до " << max_val << ".\n";
    }
}

double get_double_Input(const string& prompt, double min_val, double max_val) {
    while (true) {
        cout << prompt << endl;
        string line;
        getline(cin, line);
        if (g_logFile.is_open()) g_logFile << line << endl;
        replace(line.begin(), line.end(), ',', '.');
        stringstream ss(line);
        double value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= min_val && value <= max_val) {
            return value;
        }
        cout << "Ошибка. Введите число от " << min_val << " до " << max_val << ".\n";
    }
}

string get_string_Input(const string& prompt) {
    while (true) {
        cout << prompt;
        string str;
        getline(cin, str);
        if (g_logFile.is_open()) g_logFile << str << endl;
        if (!str.empty()) return str;
        cout << "Строка не может быть пустой.\n";
    }
}

std::set<int> inputIds(const std::set<int>& found, const std::string& objName) {
    cout << "Введите ID " << objName << " (0 — завершить ввод):\n";
    std::set<int> targets;
    std::set<int> already;

    while (true) {
        int id = get_int_Input("ID: ", 0, 1000000);
        if (id == 0) break;

        if (found.find(id) == found.end()) {
            cout << "ID " << id << " отсутствует в текущем списке!\n";
        } else if (!already.insert(id).second) {
            cout << "ID " << id << " уже добавлен!\n";
        } else {
            targets.insert(id);
        }
    }
    return targets;
}