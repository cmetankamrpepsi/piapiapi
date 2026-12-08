#include <iostream>
#include <clocale>
#include <windows.h>
#include <fstream>
#include "gts.hpp"
#include "utils.hpp"

using namespace std;

static void runMenu();

int main(int argc, char* argv[]) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF-8");

    ifstream replayFile;
    streambuf* consoleInput = cin.rdbuf();
    if (argc > 1) {
        replayFile.open(argv[1]);
        if (!replayFile) {
            cerr << "Не удалось открыть файл реплея: " << argv[1] << '\n';
            return 1;
        }
        cin.rdbuf(replayFile.rdbuf());
        cout << "[РЕПЛЕЙ] Читаю ввод из файла: " << argv[1] << '\n';
    } else if (!initLogFile()) {
        cerr << "Не удалось открыть журнал ввода\n";
        return 1;
    }

    int status = 0;
    try {
        runMenu();
    } catch (const EndOfInput&) {
        cout << "\nВвод завершён\n";
    } catch (const std::exception& error) {
        cerr << error.what() << '\n';
        status = 1;
    }
    cin.rdbuf(consoleInput);
    return status;
}

static void runMenu() {
    GTS gts;

    while (true) {
        cout << "\nГЛАВНОЕ МЕНЮ\n";
        cout << "1. Добавить трубу\n";
        cout << "2. Добавить КС\n";
        cout << "3. Просмотреть все объекты\n";
        cout << "4. Редактировать трубу\n";
        cout << "5. Редактировать КС\n";
        cout << "6. Сохранить данные\n";
        cout << "7. Загрузить данные\n";
        cout << "0. Выход\n";

        int choice = get_int_Input("Ваш выбор: ", 0, 7);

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
        case 4: gts.batchPipeOperations(); break;
        case 5: gts.batchCSOperations(); break;
        case 6: gts.saveData(); break;
        case 7: gts.loadData(); break;
        case 0: return;
        }
    }
}
