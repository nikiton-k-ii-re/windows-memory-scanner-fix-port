#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <windows.h>

bool IsReadableMemory(const MEMORY_BASIC_INFORMATION& mbi);
size_t GetTypeSize(int typeChoice);
std::string TypeName(int typeChoice);
void PrintTypeMenu();
std::vector<char> GetValueBytesFromUser(int typeChoice, size_t& valueSize);
void PrintBytesAsValue(int typeChoice, const std::vector<char>& bytes);
bool ReadBytes(HANDLE hProcess, uintptr_t address, std::vector<char>& bytes);
