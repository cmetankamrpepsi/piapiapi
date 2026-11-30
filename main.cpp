#include <iostream>
#include <clocale>
#include <windows.h>
#include <fstream>
#include <chrono>
#include <filesystem>
#include "gts.hpp"
#include "utils.hpp"

using namespace std;

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF-8");

    // Создаём папку для логов
    filesystem::create_directories("logs");

    // Перенаправляем cerr в файл лога
    redirect_output_wrapper cerr_out(cerr);
    auto now = chrono::system_clock::now();
    time_t timeNow = chrono::system_clock::to_time_t(now);
    tm localTime;
    localtime_s(&localTime, &timeNow);

    // Формируем имя файла: log_ДД_ММ_ГГГГ_ЧЧ_ММ_СС.txt
    char timeBuffer[64];
    strftime(timeBuffer, sizeof(timeBuffer), "%d_%m_%Y_%H_%M_%S", &localTime);
    string logFilename = string("logs/log_") + timeBuffer + ".txt";

    ofstream logfile(logFilename);
    if (logfile) {
        cerr_out.redirect(logfile);
    }

    cerr << "Начало сессии" << endl;

    GTS gts;

    while (true) {
        cout << "\nГЛАВНОЕ МЕНЮ\n";
        cout << "1. Добавить трубу\n2. Добавить КС\n3. Просмотреть все объекты\n";
        cout << "4. Редактировать трубу\n5. Редактировать КС\n";
        cout << "6. Удалить трубу\n7. Удалить КС\n8. Поиск труб\n9. Поиск КС\n";
        cout << "10. Пакетные операции с трубами\n11. Сохранить данные\n12. Загрузить данные\n0. Выход\n";

        int choice = get_int_Input("Ваш выбор: ", 0, 12);
        logAction("Выбран пункт меню: " + to_string(choice));

        switch (choice) {
        case 1: {
            Pipe p = inputPipe();
            gts.pipes.emplace(p.getId(), p);
            cout << "Добавлена. ID: " << p.getId() << '\n';
            break;
        }
        case 2: {
            CS c = inputCS();
            gts.stations.emplace(c.getId(), c);
            cout << "Добавлена. ID: " << c.getId() << '\n';
            break;
        }
        case 3: gts.printAll(); break;
        case 4: gts.editPipeById(); break;
        case 5: gts.editCSById(); break;
        case 6: gts.deletePipeById(); break;
        case 7: gts.deleteCSById(); break;
        case 8: gts.findPipes(); break;
        case 9: gts.findCS(); break;
        case 10: gts.batchPipeOperations(); break;
        case 11: gts.saveData(); break;
        case 12: gts.loadData(); break;
        case 0:
            cerr << "Конец сессии" << endl;
            return 0;
        }
    }
}