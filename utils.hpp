#pragma once
#include <iostream>
#include <string>

// Макрос для чтения строки с логированием в cerr
#define INPUT_LINE(in, str) std::getline(in >> std::ws, str); \
                            std::cerr << str << std::endl

// Класс для перенаправления cerr в файл
class redirect_output_wrapper
{
    std::ostream& stream;
    std::streambuf* const old_buf;
public:
    redirect_output_wrapper(std::ostream& src)
        : stream(src), old_buf(src.rdbuf()) {} 

    ~redirect_output_wrapper() {
        stream.rdbuf(old_buf);
    }

    void redirect(std::ostream& dest) {
        stream.rdbuf(dest.rdbuf());
    }
};


// Генератор ID
int generateId();
void reserveId(int id);

// Логирование
void logAction(const std::string& action);

// Функции ввода с защитой от дурака
int get_int_Input(const std::string& prompt, int min_val, int max_val);
double get_double_Input(const std::string& prompt, double min_val, double max_val);
std::string get_string_Input(const std::string& prompt);