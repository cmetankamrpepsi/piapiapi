#pragma once
#include <string>

class Pipe {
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

Pipe inputPipe();
void printPipe(const Pipe& p);
void editPipe(Pipe& p);