#pragma once

#include "Types.h"

#include <windows.h>

void PrintMatches(const ScanSession& session, size_t maxToPrint = 50);
void ReadAddress(HANDLE hProcess);
void PrintReadableRegions(HANDLE hProcess);
void InitialScan(HANDLE hProcess, ScanSession& session, bool exactScan);
void NextScanChanged(HANDLE hProcess, ScanSession& session, int filterChoice);
void EditMemoryByAddress(HANDLE hProcess);
void EditMemoryFromMatch(HANDLE hProcess, ScanSession& session);


extern int language;
