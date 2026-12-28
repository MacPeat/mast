// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// A program that says how many processors CPUID gives it, first of all, and how many Windows does, which have to be alike. Then it is
// there for a while, for run.sh to see what runs it. With a name it starts that program beside it and waits for it instead.
#include <windows.h>
#include <cpuid.h>
#include <stdio.h>
#include <string.h>

int main(int count, char **names) {
    unsigned a, b, c, d;
    __cpuid(1, a, b, c, d);
    unsigned told = b >> 16 & 0xFF;
    SYSTEM_INFO info;
    GetSystemInfo(&info);
#ifdef ROSETTA
    told = info.dwNumberOfProcessors;       // CPUID is Rosetta's there, which says 1
#endif
    if (told != info.dwNumberOfProcessors) { printf("CPUID has %u processors, Windows %lu\n", told, info.dwNumberOfProcessors); fflush(stdout); return 3; }
    if (count < 2) { printf("%u processors\n", told); fflush(stdout); Sleep(3000); return 0; }
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, sizeof path);
    strcpy(strrchr(path, '\\') + 1, names[1]);
    STARTUPINFOA start = { sizeof start };
    PROCESS_INFORMATION child;
    if (!CreateProcessA(path, NULL, NULL, NULL, FALSE, 0, NULL, NULL, &start, &child)) return 4;
    DWORD code = 5;
    WaitForSingleObject(child.hProcess, INFINITE);
    GetExitCodeProcess(child.hProcess, &code);
    return (int)code;
}
