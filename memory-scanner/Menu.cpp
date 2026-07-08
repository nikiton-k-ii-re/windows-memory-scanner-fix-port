#include "Menu.h"

#include "Scanner.h"

#include <iostream>

void PrintMainMenu() {
    std::cout << std::endl;
    std::cout << "================ Memory Scanner ================" << std::endl;
    std::cout << "  1) Read one address" << std::endl;
    std::cout << "  2) Initial exact scan" << std::endl;
    std::cout << "  3) Unknown initial scan" << std::endl;
    std::cout << "  4) Next scan - changed" << std::endl;
    std::cout << "  5) Next scan - unchanged" << std::endl;
    std::cout << "  6) Next scan - changed to value" << std::endl;
    std::cout << "  7) Edit address manually" << std::endl;
    std::cout << "  8) Edit current match by index" << std::endl;
    std::cout << "  9) Show current matches" << std::endl;
    std::cout << " 10) Print readable regions" << std::endl;
    std::cout << "  0) Exit" << std::endl;
    std::cout << "Choice: ";
}

void RunMenu(HANDLE hProcess, ScanSession& session) {
    int menuChoice = -1;

    while (menuChoice != 0) {
        PrintMainMenu();
        std::cin >> menuChoice;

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
            std::cout << "Invalid menu choice" << std::endl;
        }
    }
}
