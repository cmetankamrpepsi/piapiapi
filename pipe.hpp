#pragma once
#include <string>
#include <iostream>

class Pipe {
private:
    int id;
    std::string kilometer_mark;
    double length;
    int diameter;
    bool inRepair;

public:
    Pipe(const std::string& km, double len, int diam, bool repair);
    Pipe(int loadedId, const std::string& km, double len, int diam, bool repair);

    int getId() const;
    const std::string& getKilometerMark() const;
    double getLength() const;
    int getDiameter() const;
    bool isInRepair() const;

    bool setKilometerMark(const std::string& km);
    bool setLength(double len);
    bool setDiameter(int diam);
    void setInRepair(bool repair);
};

// Функции для работы с трубой (вынесены из класса для удобства)
Pipe inputPipe();
void printPipe(const Pipe& p);
void editPipe(Pipe& p);