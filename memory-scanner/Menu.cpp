#include "Menu.h"

#include "Scanner.h"

#include <iostream>
#include <limits>
#include <string>
#include <clocale>




int language = 1;



void SelectLanguage() {
    int choice = 0;
    std::cout << "Select language / Выберите язык:\n"
                 "1. English\n"
                 "2. Русский\n"
                 "Choice / Выбор: " << std::endl;

    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!std::cin.good()) {
        return;
    }

    if (choice == 1 || choice == 2) {
        ::language = choice;
        return;
    }
}



void PrintMainMenu() {
    std::cout << std::endl;
    std::cout << "================ Memory Scanner ================" << std::endl;
    std::cout << (language == 2 ? "  1) Прочитать один адрес" : "  1) Read one address") << std::endl;
    std::cout << (language == 2 ? "  2) Первичный точный поиск" : "  2) Initial exact scan") << std::endl;
    std::cout << (language == 2 ? "  3) Первичный поиск неизвестного значения" : "  3) Unknown initial scan") << std::endl;
    std::cout << (language == 2 ? "  4) Следующий поиск — изменилось" : "  4) Next scan - changed") << std::endl;
    std::cout << (language == 2 ? "  5) Следующий поиск — не изменилось" : "  5) Next scan - unchanged") << std::endl;
    std::cout << (language == 2 ? "  6) Следующий поиск — изменилось на значение" : "  6) Next scan - changed to value") << std::endl;
    std::cout << (language == 2 ? "  7) Изменить адрес вручную" : "  7) Edit address manually") << std::endl;
    std::cout << (language == 2 ? "  8) Изменить найденное по индексу" : "  8) Edit current match by index") << std::endl;
    std::cout << (language == 2 ? "  9) Показать текущие совпадения" : "  9) Show current matches") << std::endl;
    std::cout << (language == 2 ? " 10) Показать читаемые регионы памяти" : " 10) Print readable regions") << std::endl;
    std::cout << (language == 2 ? "  0) Выход" : "  0) Exit") << std::endl;
    std::cout << (language == 2 ? "Выбор: " : "Choice: ");
}


void RunMenu(HANDLE hProcess, ScanSession& session) {
    int menuChoice = -1;

    while (menuChoice != 0) {
        PrintMainMenu();
        if (!(std::cin >> menuChoice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (!std::cin.good()) {
                break;
            }
            menuChoice = -1;
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (!std::cin.good()) {
            break;
        }

        if (menuChoice == 1) {
            ReadAddress(hProcess);
        } else if (menuChoice == 2) {
            InitialScan(hProcess, session, true);
        } else if (menuChoice == 3) {
            InitialScan(hProcess, session, false);
        } else if (menuChoice == 4) {
            NextScanChanged(hProcess, session, 1);
        } else if (menuChoice == 5) {
            NextScanChanged(hProcess, session, 2);
        } else if (menuChoice == 6) {
            NextScanChanged(hProcess, session, 3);
        } else if (menuChoice == 7) {
            EditMemoryByAddress(hProcess);
        } else if (menuChoice == 8) {
            EditMemoryFromMatch(hProcess, session);
        } else if (menuChoice == 9) {
            PrintMatches(session);
        } else if (menuChoice == 10) {
            PrintReadableRegions(hProcess);
        } else if (menuChoice != 0) {
            std::cout << (language == 2 ?"Неправильный ввод": "Invalid menu choice") << std::endl;
        }
    }
}
