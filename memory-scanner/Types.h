#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>

struct ScanMatch {
    uintptr_t address;
    std::vector<char> previousBytes;
};

struct ScanSession {
    int typeChoice = 0;
    size_t valueSize = 0;
    std::vector<ScanMatch> matches;
};
