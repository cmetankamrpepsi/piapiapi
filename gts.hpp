#pragma once
#include <unordered_map>
#include <vector>
#include "pipe.hpp"
#include "cs_station.hpp"

class GTS {
public:
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, CS> stations;

    void printAll() const;

    // Поиск и пакетные операции
    std::vector<int> findPipes();
    std::vector<int> findCS();
    void batchPipeOperations();

    // Файлы
    void saveData();
    void loadData();

    // CRUD по ID
    void editPipeById();
    void editCSById();
    void deletePipeById();
    void deleteCSById();
};