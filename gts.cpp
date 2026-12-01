#include "gts.hpp"
#include "utils.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cctype>

using namespace std;

void GTS::printAll() const {
    cout << "\nТРУБЫ\n";
    if (pipes.empty()) cout << "Нет труб\n";
    else for (const auto& [id, p] : pipes) printPipe(p);

    cout << "\nКС\n";
    if (stations.empty()) cout << "Нет КС\n";
    else for (const auto& [id, c] : stations) printCS(c);
}

bool containsIgnoreCase(const string& str, const string& substr) {
    if (substr.empty()) return true;
    string a = str, b = substr;
    for (auto& c : a) c = tolower((unsigned char)c);
    for (auto& c : b) c = tolower((unsigned char)c);
    return a.find(b) != string::npos;
}

set<int> GTS::searchPipes() {
    set<int> found;
    if (pipes.empty()) {
        cout << "Список труб пуст!\n";
        return found;
    }

    cout << "\nФильтр поиска труб:\n";
    cout << "1. По названию\n";
    cout << "2. По признаку 'в ремонте'\n";
    cout << "3. По длине (диапазон)\n";
    cout << "4. По диаметру\n";
    int filter = get_int_Input("Выберите вариант: ", 1, 4);

    switch (filter) {
    case 1: {
        string name = get_string_Input("Введите название (или часть): ");
        for (const auto& [id, p] : pipes)
            if (containsIgnoreCase(p.getKilometerMark(), name)) found.insert(id);
        break;
    }
    case 2: {
        int rep = get_int_Input("Искать трубы:\n1. В ремонте\n2. В работе\nВыбор: ", 1, 2);
        bool targetRepair = (rep == 1);
        for (const auto& [id, p] : pipes)
            if (p.isInRepair() == targetRepair) found.insert(id);
        break;
    }
    case 3: {
        double minLen = get_double_Input("Минимальная длина: ", 0, 100000);
        double maxLen = get_double_Input("Максимальная длина: ", minLen, 100000);
        for (const auto& [id, p] : pipes)
            if (p.getLength() >= minLen && p.getLength() <= maxLen) found.insert(id);
        break;
    }
    case 4: {
        int d = get_int_Input("Диаметр: ", 1, 100000);
        for (const auto& [id, p] : pipes)
            if (p.getDiameter() == d) found.insert(id);
        break;
    }
    }
    return found;
}

set<int> GTS::searchCS() {
    set<int> found;
    if (stations.empty()) {
        cout << "Список КС пуст!\n";
        return found;
    }

    cout << "\nФильтр поиска КС:\n";
    cout << "1. По названию\n";
    cout << "2. По проценту незадействованных цехов (диапазон)\n";
    cout << "3. По классу станции\n";
    int filter = get_int_Input("Выберите вариант: ", 1, 3);

    switch (filter) {
    case 1: {
        string name = get_string_Input("Введите название (или часть): ");
        for (const auto& [id, c] : stations)
            if (containsIgnoreCase(c.getName(), name)) found.insert(id);
        break;
    }
    case 2: {
        double minPct = get_double_Input("Нижняя граница процента (0..100): ", 0, 100);
        double maxPct = get_double_Input("Верхняя граница процента: ", minPct, 100);
        for (const auto& [id, c] : stations)
            if (c.getUnusedPercentage() >= minPct && c.getUnusedPercentage() <= maxPct)
                found.insert(id);
        break;
    }
    case 3: {
        int cls = get_int_Input("Класс станции (1-3): ", 1, 3);
        for (const auto& [id, c] : stations)
            if (c.getStationClass() == cls) found.insert(id);
        break;
    }
    }
    return found;
}

void GTS::redactPipes(set<int>& targets) {
    cout << "\nОперация для выбранных труб:\n";
    cout << "1. Изменить название (добавить префикс)\n";
    cout << "2. Изменить длину\n";
    cout << "3. Изменить диаметр\n";
    cout << "4. Изменить статус ремонта\n";
    int op = get_int_Input("Выбор операции: ", 1, 4);

    switch (op) {
    case 1: {
        string prefix = get_string_Input("Префикс для названия: ");
        for (int id : targets) {
            auto it = pipes.find(id);
            if (it != pipes.end())
                it->second.setKilometerMark(prefix + it->second.getKilometerMark());
        }
        cout << "Обновлено труб: " << targets.size() << '\n';
        break;
    }
    case 2: {
        double len = get_double_Input("Новая длина: ", 0.000001, 100000);
        for (int id : targets) {
            auto it = pipes.find(id);
            if (it != pipes.end()) it->second.setLength(len);
        }
        cout << "Обновлено труб: " << targets.size() << '\n';
        break;
    }
    case 3: {
        int d = get_int_Input("Новый диаметр: ", 1, 100000);
        for (int id : targets) {
            auto it = pipes.find(id);
            if (it != pipes.end()) it->second.setDiameter(d);
        }
        cout << "Обновлено труб: " << targets.size() << '\n';
        break;
    }
    case 4: {
        int r = get_int_Input("Новый статус (1 - В ремонте, 0 - В работе): ", 0, 1);
        for (int id : targets) {
            auto it = pipes.find(id);
            if (it != pipes.end()) it->second.setInRepair(r == 1);
        }
        cout << "Обновлено труб: " << targets.size() << '\n';
        break;
    }
    }
}

void GTS::redactCS(set<int>& targets) {
    cout << "\nОперация для выбранных КС:\n";
    cout << "1. Изменить название (добавить префикс)\n";
    cout << "2. Изменить общее количество цехов\n";
    cout << "3. Изменить количество работающих цехов\n";
    cout << "4. Изменить класс станции\n";
    int op = get_int_Input("Выбор операции: ", 1, 4);

    switch (op) {
    case 1: {
        string prefix = get_string_Input("Префикс для названия: ");
        for (int id : targets) {
            auto it = stations.find(id);
            if (it != stations.end())
                it->second.setName(prefix + it->second.getName());
        }
        cout << "Обновлено КС: " << targets.size() << '\n';
        break;
    }
    case 2: {
        int w = get_int_Input("Новое общее количество цехов: ", 1, 100);
        for (int id : targets) {
            auto it = stations.find(id);
            if (it != stations.end()) {
                it->second.setWorkshopsNumbers(w);
                if (it->second.getWorkWorkshopNumbers() > w)
                    it->second.setWorkWorkshopNumbers(w);
            }
        }
        cout << "Обновлено КС: " << targets.size() << '\n';
        break;
    }
    case 3: {
        int w = get_int_Input("Новое количество работающих цехов: ", 0, 100);
        for (int id : targets) {
            auto it = stations.find(id);
            if (it != stations.end()) {
                if (w <= it->second.getWorkshopsNumbers())
                    it->second.setWorkWorkshopNumbers(w);
                else
                    it->second.setWorkWorkshopNumbers(it->second.getWorkshopsNumbers());
            }
        }
        cout << "Обновлено КС: " << targets.size() << '\n';
        break;
    }
    case 4: {
        int cls = get_int_Input("Новый класс станции (1-3): ", 1, 3);
        for (int id : targets) {
            auto it = stations.find(id);
            if (it != stations.end()) it->second.setStationClass(cls);
        }
        cout << "Обновлено КС: " << targets.size() << '\n';
        break;
    }
    }
}

void GTS::batchPipeOperations() {
    batchOperations<Pipe>(
        pipes, "труб",
        [this]() { return searchPipes(); },
        [](Pipe& p) { editPipe(p); },
        [this](std::set<int>& t) { redactPipes(t); },
        [](const Pipe& p) { printPipe(p); }
    );
}

void GTS::batchCSOperations() {
    batchOperations<CS>(
        stations, "КС",
        [this]() { return searchCS(); },
        [](CS& c) { editCS(c); },
        [this](std::set<int>& t) { redactCS(t); },
        [](const CS& c) { printCS(c); }
    );
}

void GTS::saveData() {
    string filename = get_string_Input("Имя файла для сохранения: ");
    ofstream out(filename);
    if (!out.is_open()) { cout << "Ошибка открытия файла\n"; return; }

    out << "PIPES\n";
    for (const auto& [id, p] : pipes) {
        out << p.getId() << " " << p.getKilometerMark() << " "
            << p.getLength() << " " << p.getDiameter() << " "
            << p.isInRepair() << "\n";
    }
    out << "STATIONS\n";
    for (const auto& [id, c] : stations) {
        out << c.getId() << " " << c.getName() << " "
            << c.getWorkshopsNumbers() << " " << c.getWorkWorkshopNumbers() << " "
            << c.getStationClass() << "\n";
    }
    cout << "Сохранено\n";
}

void GTS::loadData() {
    string filename = get_string_Input("Имя файла для загрузки: ");
    ifstream in(filename);
    if (!in.is_open()) { cout << "Ошибка открытия файла\n"; return; }

    pipes.clear();
    stations.clear();

    string section;
    in >> section;
    while (in) {
        if (section == "PIPES") {
            int id; string km; double len; int diam; bool rep;
            while (in >> id >> km >> len >> diam >> rep) {
                pipes.emplace(id, Pipe(id, km, len, diam, rep));
            }
            in.clear();
            in >> section;
        } else if (section == "STATIONS") {
            int id; string name; int ws, ww, cls;
            while (in >> id >> name >> ws >> ww >> cls) {
                stations.emplace(id, CS(id, name, ws, ww, cls));
            }
            break;
        } else {
            break;
        }
    }
    cout << "Загружено. Труб: " << pipes.size() << ", КС: " << stations.size() << '\n';
}