// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
// For tests/processes/logs.sh: a program that says the same thing again and again, as one does that fails and tries again. `debug` tells a
// debugger, `raise` raises exceptions that it handles, and `file PATH` writes a log of its own as an engine does. The second word is how
// many MB of text that makes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
static LONG CALLBACK handler(EXCEPTION_POINTERS *e) { return e->ExceptionRecord->ExceptionCode == 0xE0001234 ? EXCEPTION_CONTINUE_EXECUTION : EXCEPTION_CONTINUE_SEARCH; }
int main(int count, char **words) {
    if (count < 3) return 1;
    long size = atol(words[2]) << 20;
    char line[128];
    OutputDebugStringA("the first line\n");
    if (!strcmp(words[1], "debug")) for (long i = 0; i < size / 80; i++) { snprintf(line, sizeof line, "%-70ld again\n", i); OutputDebugStringA(line); if (i % 20000 == 0) Sleep(50); }
    if (!strcmp(words[1], "raise")) { AddVectoredExceptionHandler(1, handler); for (long i = 0; i < size / 500; i++) RaiseException(0xE0001234, 0, 0, NULL); }
    if (!strcmp(words[1], "file") && count > 3) {
        HANDLE f = CreateFileA(words[3], GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, 0, NULL);
        DWORD n;
        for (long i = 0; i < size / 80; i++) { snprintf(line, sizeof line, "%-78ld\r\n", i); WriteFile(f, line, 80, &n, NULL); }
        Sleep(5000);
        CloseHandle(f);
    }
    Sleep(1000);
    OutputDebugStringA("the last line\n");
    puts("done");
    return 0;
}
