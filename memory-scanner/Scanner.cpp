#include "Scanner.h"

#include "MemoryUtils.h"

#include <algorithm>
#include <cstring>
#include <iostream>
#include <vector>

void PrintMatch(const ScanMatch& match, int typeChoice, size_t index) {
    std::cout << "[" << index << "] 0x" << std::hex << match.address << std::dec << " | ";
    PrintBytesAsValue(typeChoice, match.previousBytes);
    std::cout << std::endl;
}

void PrintMatches(const ScanSession& session, size_t maxToPrint) {
    if (session.matches.empty()) {
        std::cout << "No current matches" << std::endl;
        return;
    }

    std::cout << "Current match type: " << TypeName(session.typeChoice) << std::endl;

    size_t printCount = std::min(session.matches.size(), maxToPrint);

    for (size_t i = 0; i < printCount; i++) {
        PrintMatch(session.matches[i], session.typeChoice, i);
    }

    if (session.matches.size() > maxToPrint) {
        std::cout << "... " << (session.matches.size() - maxToPrint) << " more matches not printed" << std::endl;
    }

    std::cout << "Total matches: " << session.matches.size() << std::endl;
}

void ReadAddress(HANDLE hProcess) {
    uintptr_t targetAddress;
    int typeChoice;
    size_t valueSize;

    std::cout << "Address to read, example 0x1234ABCD: ";
    std::cin >> std::hex >> targetAddress;
    std::cin >> std::dec;

    PrintTypeMenu();
    std::cin >> typeChoice;

    if (typeChoice == 4) {
        std::cout << "String byte length to read: ";
        std::cin >> valueSize;
    } else {
        valueSize = GetTypeSize(typeChoice);
    }

    if (valueSize == 0) {
        std::cout << "Invalid type or size" << std::endl;
        return;
    }

    std::vector<char> bytes(valueSize);

    if (ReadBytes(hProcess, targetAddress, bytes)) {
        std::cout << "Read 0x" << std::hex << targetAddress << std::dec << " as " << TypeName(typeChoice) << ": ";
        PrintBytesAsValue(typeChoice, bytes);
        std::cout << " | Bytes read: " << bytes.size() << std::endl;
    } else {
        std::cout << "ReadProcessMemory failed. Error: " << GetLastError() << std::endl;
    }
}

void PrintReadableRegions(HANDLE hProcess) {
    uintptr_t address = 0;
    MEMORY_BASIC_INFORMATION mbi;

    // Going through target memory map one region at a time
    while (VirtualQueryEx(hProcess, reinterpret_cast<LPCVOID>(address), &mbi, sizeof(mbi)) != 0) {
        if (IsReadableMemory(mbi)) {
            std::cout
                << "Base: 0x" << std::hex << reinterpret_cast<uintptr_t>(mbi.BaseAddress)
                << " | Size: 0x" << mbi.RegionSize
                << " | State: 0x" << mbi.State
                << " | Protect: 0x" << mbi.Protect
                << " | Type: 0x" << mbi.Type
                << std::dec << std::endl;
        }

        address = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
    }
}

void InitialScan(HANDLE hProcess, ScanSession& session, bool exactScan) {
    std::cout << std::endl;
    std::cout << (exactScan ? "Initial exact scan" : "Unknown initial scan") << std::endl;
    PrintTypeMenu();
    std::cin >> session.typeChoice;

    std::vector<char> targetBytes;

    if (exactScan) {
        targetBytes = GetValueBytesFromUser(session.typeChoice, session.valueSize);
    } else if (session.typeChoice == 4) {
        std::cout << "Unknown initial scan is only supported for int, float, and double for now" << std::endl;
        return;
    } else {
        session.valueSize = GetTypeSize(session.typeChoice);
    }

    if (session.valueSize == 0) {
        std::cout << "Invalid type" << std::endl;
        return;
    }

    session.matches.clear();

    uintptr_t address = 0;
    MEMORY_BASIC_INFORMATION mbi;
    const size_t maxMatches = 200000;

    while (VirtualQueryEx(hProcess, reinterpret_cast<LPCVOID>(address), &mbi, sizeof(mbi)) != 0) {
        if (IsReadableMemory(mbi)) {
            // Copy the region locally so scanning never dereferences remote addresses
            std::vector<char> buffer(mbi.RegionSize);
            SIZE_T bytesRead = 0;

            BOOL result = ReadProcessMemory(
                hProcess,
                mbi.BaseAddress,
                buffer.data(),
                buffer.size(),
                &bytesRead
            );

            if (result) {
                size_t step = exactScan ? 1 : session.valueSize;

                for (SIZE_T i = 0; i + session.valueSize <= bytesRead; i += step) {
                    char* currentBytes = buffer.data() + i;
                    bool isMatch = true;

                    if (exactScan) {
                        isMatch = std::memcmp(currentBytes, targetBytes.data(), session.valueSize) == 0;
                    }

                    if (isMatch) {
                        ScanMatch match;
                        match.address = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + i;
                        // Keep a snapshot so later scans can test changed/unchanged values.
                        match.previousBytes.assign(currentBytes, currentBytes + session.valueSize);
                        session.matches.push_back(match);

                        if (session.matches.size() >= maxMatches) {
                            std::cout << "Stopped at max match limit: " << maxMatches << std::endl;
                            PrintMatches(session);
                            return;
                        }
                    }
                }
            }
        }

        address = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
    }

    PrintMatches(session);
}

void NextScanChanged(HANDLE hProcess, ScanSession& session, int filterChoice) {
    if (session.matches.empty()) {
        std::cout << "No previous scan results. Run an initial scan first" << std::endl;
        return;
    }

    std::vector<char> targetBytes;
    size_t valueSize = session.valueSize;

    if (filterChoice == 3) {
        targetBytes = GetValueBytesFromUser(session.typeChoice, valueSize);

        if (valueSize != session.valueSize) {
            std::cout << "New value size does not match current scan session" << std::endl;
            return;
        }
    }

    std::vector<ScanMatch> filteredMatches;

    for (ScanMatch& match : session.matches) {
        std::vector<char> currentBytes(session.valueSize);

        if (!ReadBytes(hProcess, match.address, currentBytes)) {
            continue;
        }

        bool changed = currentBytes != match.previousBytes;
        bool keepMatch = false;

        if (filterChoice == 1) {
            keepMatch = changed;
        } else if (filterChoice == 2) {
            keepMatch = !changed;
        } else if (filterChoice == 3) {
            keepMatch = changed && currentBytes == targetBytes;
        }

        if (keepMatch) {
            match.previousBytes = currentBytes;
            filteredMatches.push_back(match);
        }
    }

    session.matches = filteredMatches;
    PrintMatches(session);
}

bool WriteValueToAddress(HANDLE hProcess, uintptr_t targetAddress, int typeChoice) {
    size_t valueSize;

    std::vector<char> newBytes = GetValueBytesFromUser(typeChoice, valueSize);

    if (newBytes.empty()) {
        std::cout << "Invalid value" << std::endl;
        return false;
    }

    SIZE_T bytesWritten = 0;

    BOOL result = WriteProcessMemory(
        hProcess,
        reinterpret_cast<LPVOID>(targetAddress),
        newBytes.data(),
        newBytes.size(),
        &bytesWritten
    );

    if (result && bytesWritten == newBytes.size()) {
        std::cout << "WriteProcessMemory succeeded | Bytes written: " << bytesWritten << std::endl;

        std::vector<char> verifyBytes(newBytes.size());

        if (ReadBytes(hProcess, targetAddress, verifyBytes)) {
            // Read back immediately to prove the write reached the target process
            std::cout << "Readback value: ";
            PrintBytesAsValue(typeChoice, verifyBytes);
            std::cout << std::endl;
        }

        return true;
    }

    std::cout << "WriteProcessMemory failed. Error: " << GetLastError() << std::endl;
    return false;
}

void EditMemoryByAddress(HANDLE hProcess) {
    uintptr_t targetAddress;
    int typeChoice;

    std::cout << "Address to edit, example 0x1234ABCD: ";
    std::cin >> std::hex >> targetAddress;
    std::cin >> std::dec;

    PrintTypeMenu();
    std::cin >> typeChoice;

    WriteValueToAddress(hProcess, targetAddress, typeChoice);
}

void EditMemoryFromMatch(HANDLE hProcess, ScanSession& session) {
    if (session.matches.empty()) {
        std::cout << "No current matches. Run a scan first" << std::endl;
        return;
    }

    PrintMatches(session);

    size_t index;
    std::cout << "Match index to edit: ";
    std::cin >> index;

    if (index >= session.matches.size()) {
        std::cout << "Invalid match index" << std::endl;
        return;
    }

    uintptr_t targetAddress = session.matches[index].address;
    std::cout << "Editing 0x" << std::hex << targetAddress << std::dec
              << " as " << TypeName(session.typeChoice) << std::endl;

    if (WriteValueToAddress(hProcess, targetAddress, session.typeChoice)) {
        std::vector<char> updatedBytes(session.valueSize);

        if (ReadBytes(hProcess, targetAddress, updatedBytes)) {
            session.matches[index].previousBytes = updatedBytes;
        }
    }
}
