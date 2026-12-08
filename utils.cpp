#include "utils.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <filesystem>
#include <chrono>
#include <ctime>
#include <limits>
#include <stdexcept>

using namespace std;

ofstream g_logFile;

bool initLogFile() {
    error_code error;
    filesystem::create_directories("logs", error);
    if (error) return false;
    auto now = chrono::system_clock::now();
    time_t timeNow = chrono::system_clock::to_time_t(now);
    tm localTime;
    localtime_s(&localTime, &timeNow);
    char timeBuffer[64];
    strftime(timeBuffer, sizeof(timeBuffer), "%d_%m_%Y_%H_%M_%S", &localTime);
    g_logFile.open("logs/log_" + string(timeBuffer) + ".txt");
    return g_logFile.is_open();
}

int& nextObjectId() {
    static int nextId = 1;
    return nextId;
}

int generateId() {
    if (nextObjectId() == numeric_limits<int>::max())
        throw overflow_error("Закончились доступные ID объектов");
    return nextObjectId()++;
}

void reserveId(int id) {
    if (id >= nextObjectId()) nextObjectId() = id + 1;
}

static string readInputLine() {
    string line;
    if (!getline(cin, line)) throw EndOfInput{};
    if (g_logFile.is_open()) {
        g_logFile << line << endl;
        if (!g_logFile) throw runtime_error("Не удалось записать ввод в журнал");
    }
    return line;
}

int get_int_Input(const string& prompt, int min_val, int max_val) {
    while (true) {
        cout << prompt << endl;
        string line = readInputLine();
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
        string line = readInputLine();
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
        string str = readInputLine();
        if (!str.empty()) return str;
        cout << "Строка не может быть пустой.\n";
    }
}

std::set<int> inputIds(const std::set<int>& found, const std::string& objName) {
    cout << "Введите ID " << objName << " (0 — завершить ввод):\n";
    std::set<int> targets;

    while (true) {
        int id = get_int_Input("ID: ", 0, numeric_limits<int>::max() - 1);
        if (id == 0) break;

        if (found.find(id) == found.end()) {
            cout << "ID " << id << " отсутствует в текущем списке!\n";
        } else if (!targets.insert(id).second) {
            cout << "ID " << id << " уже добавлен!\n";
        }
    }
    return targets;
}
