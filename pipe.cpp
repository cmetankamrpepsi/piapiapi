#include "pipe.hpp"
#include "utils.hpp"
#include <iostream>

using namespace std;

Pipe::Pipe(const string& km, double len, int diam, bool repair)
    : id(generateId()), kilometer_mark(km), length(len), diameter(diam), inRepair(repair) {}

Pipe::Pipe(int loadedId, const string& km, double len, int diam, bool repair)
    : id(loadedId), kilometer_mark(km), length(len), diameter(diam), inRepair(repair) {
    reserveId(loadedId);
}

int Pipe::getId() const { return id; }
const string& Pipe::getKilometerMark() const { return kilometer_mark; }
double Pipe::getLength() const { return length; }
int Pipe::getDiameter() const { return diameter; }
bool Pipe::isInRepair() const { return inRepair; }

bool Pipe::setKilometerMark(const string& km) {
    if (km.empty()) return false;
    kilometer_mark = km; return true;
}
bool Pipe::setLength(double len) {
    if (len <= 0 || len > 100000) return false;
    length = len; return true;
}
bool Pipe::setDiameter(int diam) {
    if (diam <= 0) return false;
    diameter = diam; return true;
}
void Pipe::setInRepair(bool repair) { inRepair = repair; }

Pipe inputPipe() {
    string km = get_string_Input("Введите название/отметку трубы: ");
    double len = get_double_Input("Введите длину трубы: ", 0.000001, 100000);
    int diam = get_int_Input("Введите диаметр трубы: ", 1, 100000);
    int choice = get_int_Input("Труба в ремонте? (1 - Да, 0 - Нет): ", 0, 1);
    return Pipe(km, len, diam, choice == 1);
}

void printPipe(const Pipe& p) {
    cout << "\nID: " << p.getId() << "\nНазвание/отметка: " << p.getKilometerMark()
         << "\nДлина: " << p.getLength() << "\nДиаметр: " << p.getDiameter()
         << "\nВ ремонте: " << (p.isInRepair() ? "Да" : "Нет") << "\n";
}

void editPipe(Pipe& p) {
    cout << "\nРедактирование трубы ID " << p.getId() << '\n';
    cout << "1. Изменить название/отметку\n2. Изменить длину\n3. Изменить диаметр\n4. Изменить статус ремонта\n";
    int choice = get_int_Input("Ваш выбор: ", 1, 4);
    switch (choice) {
    case 1: p.setKilometerMark(get_string_Input("Новое название: ")); break;
    case 2: p.setLength(get_double_Input("Новая длина: ", 0.000001, 100000)); break;
    case 3: p.setDiameter(get_int_Input("Новый диаметр: ", 1, 100000)); break;
    case 4: p.setInRepair(get_int_Input("В ремонте? (1 - Да, 0 - Нет): ", 0, 1) == 1); break;
    }
    logAction("Отредактирована труба ID " + to_string(p.getId()));
}