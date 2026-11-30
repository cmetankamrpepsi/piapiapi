#pragma once
#include <string>
#include <iostream>

class CS {
private:
    int id;
    std::string CS_name;
    int workshops_numbers;
    int work_workshop_numbers;
    int stationClass;

public:
    CS(const std::string& name, int workshops, int working, int station);
    CS(int loadedId, const std::string& name, int workshops, int working, int station);

    int getId() const;
    const std::string& getName() const;
    int getWorkshopsNumbers() const;
    int getWorkWorkshopNumbers() const;
    int getStationClass() const;
    double getUnusedPercentage() const;

    void setName(const std::string& name);
    void setWorkshopsNumbers(int workshops);
    void setWorkWorkshopNumbers(int working);
    void setStationClass(int station);
};

CS inputCS();
void printCS(const CS& c);
void editCS(CS& c);