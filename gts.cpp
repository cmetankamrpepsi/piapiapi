#include "gts.hpp"
#include "utils.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

void GTS::printAll() const {
    cout << "\nТРУБЫ\n";
    if (pipes.empty()) cout << "Труб нет.\n";
    for (const auto& item : pipes) printPipe(item.second);

    cout << "\nКС\n";
    if (stations.empty()) cout << "Компрессорных станций нет.\n";
    for (const auto& item : stations) printCS(item.second);
}

vector<int> GTS::findPipes() {
    vector<int> result;
    cout << "\n1. По названию\n2. По признаку ремонта\n";
    int choice = get_int_Input("Выберите фильтр: ", 1, 2);

    if (choice == 1) {
        string name = get_string_Input("Введите название для поиска: ");
        for (const auto& item : pipes) {
            if (item.second.getKilometerMark().find(name) != string::npos) result.push_back(item.first);
        }
    } else {
        bool repair = get_int_Input("В ремонте? (1 - Да, 0 - Нет): ", 0, 1) == 1;
        for (const auto& item : pipes) {
            if (item.second.isInRepair() == repair) result.push_back(item.first);
        }
    }
    logAction("Выполнен поиск труб");
    return result;
}

vector<int> GTS::findCS() {
    vector<int> result;
    cout << "\n1. По названию\n2. По проценту незадействованных цехов\n";
    int choice = get_int_Input("Выберите фильтр: ", 1, 2);

    if (choice == 1) {
        string name = get_string_Input("Введите название для поиска: ");
        for (const auto& item : stations) {
            if (item.second.getName().find(name) != string::npos) result.push_back(item.first);
        }
    } else {
        double minPercent = get_double_Input("Минимальный процент (0-100): ", 0, 100);
        double maxPercent = get_double_Input("Максимальный процент (0-100): ", minPercent, 100);
        for (const auto& item : stations) {
            double percent = item.second.getUnusedPercentage();
            if (percent >= minPercent && percent <= maxPercent) result.push_back(item.first);
        }
    }
    logAction("Выполнен поиск КС");
    return result;
}

void GTS::batchPipeOperations() {
    vector<int> foundIds = findPipes();
    if (foundIds.empty()) { cout << "Нет труб для пакетной операции.\n"; return; }

    cout << "\nНайденные трубы:\n";
    for (int id : foundIds) printPipe(pipes.at(id));

    cout << "\n1. Выбрать все найденные\n2. Выбрать конкретные\n";
    int choice = get_int_Input("Ваш выбор: ", 1, 2);

    vector<int> selectedIds;
    if (choice == 1) {
        selectedIds = foundIds;
    } else {
        cout << "Введите ID (0 - завершить):\n";
        while (true) {
            int id = get_int_Input("ID: ", 0, 2147483647);
            if (id == 0) break;
            if (find(foundIds.begin(), foundIds.end(), id) == foundIds.end()) {
                cout << "Этого ID нет среди найденных.\n"; continue;
            }
            if (find(selectedIds.begin(), selectedIds.end(), id) != selectedIds.end()) {
                cout << "Уже выбран.\n"; continue;
            }
            selectedIds.push_back(id);
        }
    }

    if (selectedIds.empty()) { cout << "Ничего не выбрано.\n"; return; }

    cout << "\n1. Изменить статус ремонта\n2. Удалить\n";
    int op = get_int_Input("Операция: ", 1, 2);

    if (op == 1) {
        bool repair = get_int_Input("Статус ремонта (1 - Да, 0 - Нет): ", 0, 1) == 1;
        for (int id : selectedIds) pipes.at(id).setInRepair(repair);
        cout << "Отредактировано труб: " << selectedIds.size() << "\n";
    } else {
        for (int id : selectedIds) pipes.erase(id);
        cout << "Удалено труб: " << selectedIds.size() << "\n";
    }
    logAction("Пакетные операции с трубами");
}

void GTS::saveData() {
    string filename = get_string_Input("Введите имя файла для сохранения: ");
    ofstream fout(filename);
    if (!fout.is_open()) { cout << "Ошибка открытия файла.\n"; return; }

    fout << "PIPE_DATA 1\n" << pipes.size() << '\n';
    for (const auto& item : pipes) {
        const Pipe& p = item.second;
        fout << p.getId() << ' ' << quoted(p.getKilometerMark()) << ' '
             << p.getLength() << ' ' << p.getDiameter() << ' ' << p.isInRepair() << '\n';
    }

    fout << stations.size() << '\n';
    for (const auto& item : stations) {
        const CS& c = item.second;
        fout << c.getId() << ' ' << quoted(c.getName()) << ' '
             << c.getWorkshopsNumbers() << ' ' << c.getWorkWorkshopNumbers() << ' ' << c.getStationClass() << '\n';
    }
    cout << "Сохранено.\n";
    logAction("Сохранение данных");
}

void GTS::loadData() {
    string filename = get_string_Input("Введите имя файла для загрузки: ");
    ifstream fin(filename);
    if (!fin.is_open()) { cout << "Файл не найден.\n"; return; }

    string header; int version;
    if (!(fin >> header >> version) || header != "PIPE_DATA" || version != 1) {
        cout << "Неверный формат.\n"; return;
    }

    unordered_map<int, Pipe> loadedPipes;
    unordered_map<int, CS> loadedStations;
    int pipeCount;

    if (fin >> pipeCount) {
        for (int i = 0; i < pipeCount; ++i) {
            int id, diam; double len; bool rep; string name;
            fin >> id >> quoted(name) >> len >> diam >> rep;
            loadedPipes.emplace(id, Pipe(id, name, len, diam, rep));
        }
    }

    int stationCount;
    if (fin >> stationCount) {
        for (int i = 0; i < stationCount; ++i) {
            int id, ws, wrk, st; string name;
            fin >> id >> quoted(name) >> ws >> wrk >> st;
            loadedStations.emplace(id, CS(id, name, ws, wrk, st));
        }
    }

    pipes.swap(loadedPipes);
    stations.swap(loadedStations);
    cout << "Загружено.\n";
    logAction("Загрузка данных");
}

void GTS::editPipeById() {
    int id = get_int_Input("Введите ID трубы: ", 1, 2147483647);
    auto it = pipes.find(id);
    if (it == pipes.end()) { cout << "Не найдена.\n"; return; }
    editPipe(it->second);
}

void GTS::editCSById() {
    int id = get_int_Input("Введите ID КС: ", 1, 2147483647);
    auto it = stations.find(id);
    if (it == stations.end()) { cout << "Не найдена.\n"; return; }
    editCS(it->second);
}

void GTS::deletePipeById() {
    int id = get_int_Input("Введите ID трубы: ", 1, 2147483647);
    if (pipes.erase(id)) cout << "Удалена.\n"; else cout << "Не найдена.\n";
    logAction("Удаление трубы");
}

void GTS::deleteCSById() {
    int id = get_int_Input("Введите ID КС: ", 1, 2147483647);
    if (stations.erase(id)) cout << "Удалена.\n"; else cout << "Не найдена.\n";
    logAction("Удаление КС");
}