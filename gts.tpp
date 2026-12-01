#include <iostream>
#include "utils.hpp"
using namespace std;

template<typename T>
void GTS::batchOperations(
    std::unordered_map<int, T>& container,
    const std::string& objName,
    std::function<std::set<int>()> searchFunc,
    std::function<void(T&)> editOneFunc,
    std::function<void(std::set<int>&)> redactFunc,
    std::function<void(const T&)> printFunc
) {
    cout << "\nРедактирование " << objName << "\n";
    cout << "1. Посмотреть все " << objName << "\n";
    cout << "2. Поиск по фильтру\n";
    int mode = get_int_Input("Выберите: ", 1, 2);

    std::set<int> found;
    if (mode == 1) {
        for (const auto& [id, obj] : container) found.insert(id);
        if (found.empty()) {
            cout << objName << " нет\n";
            return;
        }
    } else {
        found = searchFunc();
        if (found.empty()) {
            cout << "Ничего не найдено\n";
            return;
        }
    }

    cout << "\nСписок (" << found.size() << "):\n";
    for (int id : found) printFunc(container.at(id));

    cout << "\n1. Редактировать все\n";
    cout << "2. Редактировать по ID\n";
    cout << "3. Удалить все\n";
    cout << "4. Удалить по ID\n";
    cout << "0. Отмена\n";
    int act = get_int_Input("Выберите действие: ", 0, 4);

    if (act == 0) return;

    std::set<int> targets;
    if (act == 1 || act == 3) {
        targets = found;
    } else {
        targets = inputIds(found, objName);
    }

    if (targets.empty()) {
        cout << "Ничего не выбрано\n";
        return;
    }

    switch (act) {
    case 1:
        if (targets.size() == 1) {
            editOneFunc(container.at(*targets.begin()));
        } else {
            redactFunc(targets);
        }
        break;
    case 2:
        for (int id : targets) {
            cout << "\n--- " << objName << " ID " << id << " ---\n";
            printFunc(container.at(id));
            editOneFunc(container.at(id));
        }
        break;
    case 3:
    case 4:
        for (int id : targets) container.erase(id);
        cout << "Удалено " << objName << ": " << targets.size() << '\n';
        break;
    }
}