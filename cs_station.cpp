#include "cs_station.hpp"
#include "utils.hpp"
#include <iostream>

using namespace std;

CS::CS(const string& name, int workshops, int working, int station)
    : id(generateId()), CS_name(name), workshops_numbers(workshops), work_workshop_numbers(working), stationClass(station) {}

CS::CS(int loadedId, const string& name, int workshops, int working, int station)
    : id(loadedId), CS_name(name), workshops_numbers(workshops), work_workshop_numbers(working), stationClass(station) {
    reserveId(loadedId);
}

int CS::getId() const { return id; }
const string& CS::getName() const { return CS_name; }
int CS::getWorkshopsNumbers() const { return workshops_numbers; }
int CS::getWorkWorkshopNumbers() const { return work_workshop_numbers; }
int CS::getStationClass() const { return stationClass; }
double CS::getUnusedPercentage() const {
    if (workshops_numbers == 0) return 0.0;
    return 100.0 * (workshops_numbers - work_workshop_numbers) / workshops_numbers;
}

void CS::setName(const string& name) { CS_name = name; }
void CS::setWorkshopsNumbers(int workshops) { workshops_numbers = workshops; }
void CS::setWorkWorkshopNumbers(int working) { work_workshop_numbers = working; }
void CS::setStationClass(int station) { stationClass = station; }

CS inputCS() {
    string name = get_string_Input("Введите название КС: ");
    int workshops = get_int_Input("Введите общее количество цехов (1-100): ", 1, 100);
    int working = get_int_Input("Введите количество работающих цехов: ", 0, workshops);
    int station = get_int_Input("Введите класс станции (1-3): ", 1, 3);
    return CS(name, workshops, working, station);
}

void printCS(const CS& c) {
    cout << "\nID: " << c.getId() << "\nНазвание: " << c.getName()
         << "\nВсего цехов: " << c.getWorkshopsNumbers() << "\nЦехов в работе: " << c.getWorkWorkshopNumbers()
         << "\nКласс станции: " << c.getStationClass() << "\nНезадействовано: " << c.getUnusedPercentage() << "%\n";
}

void editCS(CS& c) {
    cout << "\nРедактирование КС ID " << c.getId() << '\n';
    cout << "1. Изменить название\n2. Изменить количество цехов\n3. Изменить количество работающих цехов\n4. Изменить класс станции\n";
    int choice = get_int_Input("Ваш выбор: ", 1, 4);
    switch (choice) {
    case 1: c.setName(get_string_Input("Новое название: ")); break;
    case 2: {
        int w = get_int_Input("Новое общее количество цехов: ", 1, 100);
        c.setWorkshopsNumbers(w);
        if (c.getWorkWorkshopNumbers() > w) c.setWorkWorkshopNumbers(w);
        break;
    }
    case 3: c.setWorkWorkshopNumbers(get_int_Input("Количество работающих цехов: ", 0, c.getWorkshopsNumbers())); break;
    case 4: c.setStationClass(get_int_Input("Класс станции (1-3): ", 1, 3)); break;
    }
    logAction("Отредактирована КС ID " + to_string(c.getId()));
}