#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include <set>
#include <functional>
#include <iostream>
#include "pipe.hpp"
#include "cs_station.hpp"
#include "utils.hpp"

class GTS {
public:
    void addPipe(const Pipe& pipe);
    void addCS(const CS& station);
    void printAll() const;
    void saveData();
    void loadData();

    void batchPipeOperations();
    void batchCSOperations();

private:
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, CS> stations;

    std::set<int> searchPipes();
    std::set<int> searchCS();
    void redactPipes(std::set<int>& targets);
    void redactCS(std::set<int>& targets);

    template<typename T>
    void batchOperations(
        std::unordered_map<int, T>& container,
        const std::string& objName,
        std::function<std::set<int>()> searchFunc,
        std::function<void(T&)> editOneFunc,
        std::function<void(std::set<int>&)> redactFunc,
        std::function<void(const T&)> printFunc
    );
};

#include "gts.tpp"