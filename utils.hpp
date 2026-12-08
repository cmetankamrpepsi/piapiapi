#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <set>

extern std::ofstream g_logFile;

struct EndOfInput {};

bool initLogFile();

int generateId();
void reserveId(int id);

int get_int_Input(const std::string& prompt, int min_val, int max_val);
double get_double_Input(const std::string& prompt, double min_val, double max_val);
std::string get_string_Input(const std::string& prompt);

std::set<int> inputIds(const std::set<int>& found, const std::string& objName);
