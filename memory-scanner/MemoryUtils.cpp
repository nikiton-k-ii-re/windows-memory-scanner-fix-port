#include "MemoryUtils.h"
#include "Scanner.h"
#include <cstring>
#include <iostream>

bool IsReadableMemory(const MEMORY_BASIC_INFORMATION& mbi) {
    if (mbi.State != MEM_COMMIT) {
        return false;
    }

    if (mbi.Protect & PAGE_GUARD) {
        return false;
    }

    if (mbi.Protect == PAGE_NOACCESS) {
        return false;
    }

    DWORD readableProtections =
        PAGE_READONLY |
        PAGE_READWRITE |
        PAGE_WRITECOPY |
        PAGE_EXECUTE_READ |
        PAGE_EXECUTE_READWRITE |
        PAGE_EXECUTE_WRITECOPY;

    return (mbi.Protect & readableProtections) != 0;
}

size_t GetTypeSize(int typeChoice) {
    if (typeChoice == 1) {
        return sizeof(int);
    }

    if (typeChoice == 2) {
        return sizeof(float);
    }

    if (typeChoice == 3) {
        return sizeof(double);
    }

    return 0;
}

std::string TypeName(int typeChoice) {
    if (typeChoice == 1) {
        return "int";
    }

    if (typeChoice == 2) {
        return "float";
    }

    if (typeChoice == 3) {
        return "double";
    }

    if (typeChoice == 4) {
        return "string";
    }

    return "unknown";
}

void PrintTypeMenu() {
    std::cout << std::endl;
    std::cout << (language == 2 ? "Тип значения" : "Value type") << std::endl;
    std::cout << (language == 2 ? "  1) int    - 4 байта, целые числа, например 100" : "  1) int    - 4 bytes, whole numbers like 100") << std::endl;
    std::cout << (language == 2 ? "  2) float  - 4 байта, дробные числа, например 3.5f" : "  2) float  - 4 bytes, decimals like 3.5f") << std::endl;
    std::cout << (language == 2 ? "  3) double - 8 байт, дробные числа, например 42.23" : "  3) double - 8 bytes, decimals like 42.23") << std::endl;
    std::cout << (language == 2 ? "  4) string - текстовые байты, например Dave" : "  4) string - text bytes like Dave") << std::endl;
    std::cout << (language == 2 ? "Выбор: " : "Choice: ");
}


std::vector<char> GetValueBytesFromUser(int typeChoice, size_t& valueSize) {
    std::vector<char> bytes;

    if (typeChoice == 1) {
        int value;
        valueSize = sizeof(value);

        std::cout << (language == 2 ? "Введите значение типа int:" : "Enter int value:") << std::endl;
        std::cin >> value;

        bytes.resize(valueSize);
        std::memcpy(bytes.data(), &value, valueSize);
    }
    else if (typeChoice == 2) {
        float value;
        valueSize = sizeof(value);

        std::cout << (language == 2 ? "Введите значение типа float:" : "Enter float value:") << std::endl;
        std::cin >> value;

        bytes.resize(valueSize);
        std::memcpy(bytes.data(), &value, valueSize);
    }
    else if (typeChoice == 3) {
        double value;
        valueSize = sizeof(value);

        std::cout << (language == 2 ? "Введите значение типа double:" : "Enter double value:") << std::endl;
        std::cin >> value;

        bytes.resize(valueSize);
        std::memcpy(bytes.data(), &value, valueSize);
    }
    else if (typeChoice == 4) {
        std::string value;

        std::cout << (language == 2 ? "Введите строковое значение (string):" : "Enter string value:") << std::endl;
        std::cin >> value;

        valueSize = value.size();
        bytes.assign(value.begin(), value.end());
    }

    return bytes;
}

void PrintBytesAsValue(int typeChoice, const std::vector<char>& bytes) {
    if (typeChoice == 1 && bytes.size() == sizeof(int)) {
        int value;
        std::memcpy(&value, bytes.data(), sizeof(value));
        std::cout << value;
    } else if (typeChoice == 2 && bytes.size() == sizeof(float)) {
        float value;
        std::memcpy(&value, bytes.data(), sizeof(value));
        std::cout << value;
    } else if (typeChoice == 3 && bytes.size() == sizeof(double)) {
        double value;
        std::memcpy(&value, bytes.data(), sizeof(value));
        std::cout << value;
    } else if (typeChoice == 4) {
        std::string value(bytes.begin(), bytes.end());
        std::cout << value;
    } else {
        std::cout << "<invalid>";
    }
}

bool ReadBytes(HANDLE hProcess, uintptr_t address, std::vector<char>& bytes) {
    SIZE_T bytesRead = 0;

    BOOL result = ReadProcessMemory(
        hProcess,
        reinterpret_cast<LPCVOID>(address),
        bytes.data(),
        bytes.size(),
        &bytesRead
    );

    return result && bytesRead == bytes.size();
}
