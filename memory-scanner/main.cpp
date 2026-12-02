#include "Menu.h"
#include "Types.h"
#include "Scanner.h" // подключаем заголовки функций

#include <iostream>
#include <limits>
#include <windows.h>
#include <clocale> // подключаем библиотеки



int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8"); // добавляем кодировку utf-8
    DWORD PID; // создаем переменную PID
    ScanSession session; // создаем локальную переменную типа ScanSession которая обьявлена в Types.h

    SelectLanguage(); // вызываем функции выбора языка

    std::cout << "Please enter a PID:" << std::endl; // выводим прозьбу ввести PID процесса
    if (!(std::cin >> PID)) {
        std::cin.clear(); // очищам флаги потока
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очищаем буфер ввода
        std::cout << "Invalid PID" << std::endl; // выводим ошибку
        return 1;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');   // очищаем буфер
    if (!std::cin.good()) { // если c cin чето случилось
        std::cout << "Invalid PID" << std::endl; // выводим ошибку
        return 1;
    }

    HANDLE hProcess = OpenProcess(
        PROCESS_VM_READ | PROCESS_QUERY_INFORMATION | PROCESS_VM_WRITE | PROCESS_VM_OPERATION,
        FALSE,
        PID
    ); // получаем хендл процесса

    if (hProcess == NULL) {
        std::cout << "OpenProcess failed. Error: " << GetLastError() << std::endl;
        return 1;
    } // ошибка если ключ хендла оказался пустым

    std::cout << "OpenProcess succeeded" << std::endl; // если все гладко пишем что все удалось
    
    RunMenu(hProcess, session); // запускаем меню

    CloseHandle(hProcess); // окгда функция возвращается закрываем хенлдл
}
