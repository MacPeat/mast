// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// leaves CODE: ends with much still going on: threads that count, sleep, wait, read and hold a lock, files, memory and events. The app
// runs it more than once, and each time it has to find a process like a new one.

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

static volatile LONG counted, began;
static CRITICAL_SECTION section;
static HANDLE never, reads, writes;

static DWORD WINAPI counts(void *unused) { InterlockedIncrement(&began); for (;;) counted++; }
static DWORD WINAPI allocates(void *unused) { InterlockedIncrement(&began); for (;;) free(malloc(1000)); }
static DWORD WINAPI sleeps(void *unused) { InterlockedIncrement(&began); for (;;) Sleep(5); }
static DWORD WINAPI waits(void *unused) { InterlockedIncrement(&began); return WaitForSingleObject(never, INFINITE); }
static DWORD WINAPI enters(void *unused) { InterlockedIncrement(&began); EnterCriticalSection(&section); return 0; }
static DWORD WINAPI reading(void *unused) { char c; DWORD n; InterlockedIncrement(&began); ReadFile(reads, &c, 1, &n, 0); return 0; }

int main(int count, char **arguments) {
    static DWORD (WINAPI *const all[])(void *) = {counts, allocates, sleeps, waits, enters, reading};
    enum { THREADS = sizeof all / sizeof *all, SIZE = 32 << 20 };
    char path[MAX_PATH];
    DWORD handles = 0, size = 0;
    int clean = 1;
    if (counted || began) puts("The program's own data is the last one's.");
    never = CreateEventA(0, 0, 0, "never");
    if (GetLastError() == ERROR_ALREADY_EXISTS) puts("The event is the last one's.");
    GetProcessHandleCount(GetCurrentProcess(), &handles);
    GetTempPathA(sizeof path, path);
    strcat(path, "leaves.txt");
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0);
    if (file == INVALID_HANDLE_VALUE) printf("The file is the last one's: %lu.\n", GetLastError());
    WriteFile(file, path, 10, &size, 0);
    char *memory = VirtualAlloc((void *)0, SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    for (int i = 0; memory && i < SIZE; i += 4096) { clean &= !memory[i]; memory[i] = 1; }
    printf("%s memory, %lu handles, %lu bytes.\n", memory && clean ? "Clean" : "Used", handles, size);
    InitializeCriticalSection(&section);
    EnterCriticalSection(&section);
    CreatePipe(&reads, &writes, 0, 0);
    for (int i = 0; i < THREADS; i++) CreateThread(0, 0, all[i], 0, 0, 0);
    while (began < THREADS || !counted) Sleep(1);
    Sleep(20);
    puts("It ends.");
    fflush(stdout);
    ExitProcess(count > 1 ? atoi(arguments[1]) : 0);
}
