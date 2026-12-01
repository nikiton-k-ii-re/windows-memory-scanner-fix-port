#include "Menu.h"
#include "Types.h"

#include <iostream>
#include <limits>
#include <windows.h>
#include <clocale>



int main() {
    setlocale(LC_ALL, "Russian");
    DWORD PID;
    ScanSession session;

    std::cout << "Please enter a PID:" << std::endl;
    if (!(std::cin >> PID)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid PID" << std::endl;
        return 1;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!std::cin.good()) {
        std::cout << "Invalid PID" << std::endl;
        return 1;
    }

    HANDLE hProcess = OpenProcess(
        PROCESS_VM_READ | PROCESS_QUERY_INFORMATION | PROCESS_VM_WRITE | PROCESS_VM_OPERATION,
        FALSE,
        PID
    );

    if (hProcess == NULL) {
        std::cout << "OpenProcess failed. Error: " << GetLastError() << std::endl;
        return 1;
    }

    std::cout << "OpenProcess succeeded" << std::endl;
    SelectLanguage();
    RunMenu(hProcess, session);

    CloseHandle(hProcess);
}
