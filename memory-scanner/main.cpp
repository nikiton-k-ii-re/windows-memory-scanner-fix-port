#include "Menu.h"
#include "Types.h"

#include <iostream>
#include <windows.h>

int main() {
    DWORD PID;
    ScanSession session;

    std::cout << "Please enter a PID:" << std::endl;
    std::cin >> PID;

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
    RunMenu(hProcess, session);

    CloseHandle(hProcess);
}
