// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// What a process learns of another: how much of the processor's time it used, by GetProcessTimes and QueryProcessCycleTime, as Steam's
// browser measures its other processes, and ends if it can't; the path of its program, by NtQueryInformationProcess; and the list of all
// processes, by NtQuerySystemInformation. AION 2's protection asks for both.
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <winternl.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <string.h>
static int checks, failed;
#define IS(what, it) do { checks++; if (!(it)) { failed++; printf("FAIL: %s, error %lu\n", what, GetLastError()); } } while (0)

static double used(HANDLE p) {
    FILETIME a, b, k, u;
    if (!GetProcessTimes(p, &a, &b, &k, &u)) return -1;
    return (((ULONGLONG)k.dwHighDateTime << 32 | k.dwLowDateTime) + ((ULONGLONG)u.dwHighDateTime << 32 | u.dwLowDateTime)) / 1e4;
}
static double cycles(HANDLE p) { ULONG64 c = 0; return QueryProcessCycleTime(p, &c) ? c / 1e6 : -1; }
static void busy(DWORD ms) { DWORD t = GetTickCount(); volatile int n = 0; while (GetTickCount() - t < ms) for (int i = 0; i < 100000; i++) n = n + i; }

// A thread that waits by giving way over and over, as games do between frames, doesn't keep a processor busy with it.
static void giving_way(void) {
    for (int kind = 0; kind < 2; kind++) {
        FILETIME a, b, k0, u0, k1, u1;
        GetThreadTimes(GetCurrentThread(), &a, &b, &k0, &u0);
        DWORD begun = GetTickCount();
        while (GetTickCount() - begun < 500) if (kind) SwitchToThread(); else Sleep(0);
        GetThreadTimes(GetCurrentThread(), &a, &b, &k1, &u1);
        double ms = ((k1.dwLowDateTime - k0.dwLowDateTime) + (double)(u1.dwLowDateTime - u0.dwLowDateTime)) / 1e4;
        if (ms > 250) printf("%.0f of 500 ms\n", ms);
        IS(kind ? "SwitchToThread over and over" : "Sleep(0) over and over", ms <= 250);
    }
}
// Two threads that hand a word to each other so still do it quickly.
static volatile LONG ball;
static DWORD WINAPI other_side(void *n) { for (LONG i = 0; i < (LONG)(INT_PTR)n; i++) { while (ball != 2 * i + 1) Sleep(0); ball = 2 * i + 2; } return 0; }
static void to_and_fro(void) {
    LONG rounds = 20000;
    HANDLE t = CreateThread(NULL, 0, other_side, (void *)(INT_PTR)rounds, 0, NULL);
    DWORD begun = GetTickCount();
    for (LONG i = 0; i < rounds; i++) { ball = 2 * i + 1; while (ball != 2 * i + 2) Sleep(0); }
    DWORD took = GetTickCount() - begun;
    WaitForSingleObject(t, 5000);
    CloseHandle(t);
    if (took > 2000) printf("%lu ms\n", took);
    IS("a word to and fro", took <= 2000);
}

typedef LONG (NTAPI *ProcessFn)(HANDLE, ULONG, void *, ULONG, ULONG *);
typedef LONG (NTAPI *SystemFn)(ULONG, void *, ULONG, ULONG *);
static char room[4 << 20];
static DWORD WINAPI wait_for_end(void *end) { return WaitForSingleObject(end, 20000); }
static void names(HANDLE p, DWORD id, DWORD first, const char *path) {
    ProcessFn ask = (ProcessFn)(void *)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQueryInformationProcess");
    SystemFn list = (SystemFn)(void *)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQuerySystemInformation");
    union { UNICODE_STRING s; char b[2048]; } u;
    WCHAR want[MAX_PATH];
    ULONG got = 0;
    MultiByteToWideChar(CP_ACP, 0, path, -1, want, MAX_PATH);
    for (int own = 0; own < 2; own++) {
        HANDLE of = own ? GetCurrentProcess() : p;
        IS("its path", !ask(of, 43, &u, sizeof u, &got) && u.s.Length == 2 * wcslen(want) && !memcmp(u.s.Buffer, want, u.s.Length) && got == sizeof u.s + u.s.Length + 2);
        IS("its command line", !ask(of, 60, &u, sizeof u, &got) && (own ? !wcscmp(u.s.Buffer, GetCommandLineW()) : u.s.Length > 10 && !memcmp((char *)u.s.Buffer + u.s.Length - 10, L" busy", 10)));
        IS("a small room", ask(of, 43, &u, 20, &got) == (LONG)0xC0000004 && got > 20);
        IS("the device's path", !ask(of, 27, &u, sizeof u, &got) && u.s.Length > 16 && !memcmp(u.s.Buffer, L"\\Device\\", 16));
    }
    // Both calls put the initial thread first, in this process and in another.
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    THREADENTRY32 e = { sizeof e };
    DWORD ours = 0, theirs = 0;
    for (BOOL ok = Thread32First(snap, &e); ok; ok = Thread32Next(snap, &e)) {
        if (e.th32OwnerProcessID == GetCurrentProcessId() && !ours) ours = e.th32ThreadID;
        if (e.th32OwnerProcessID == id && !theirs) theirs = e.th32ThreadID;
    }
    CloseHandle(snap);
    IS("our first thread in the snapshot", ours == GetCurrentThreadId());
    IS("the other's first thread in the snapshot", theirs == first);
    IS("no room", list(5, NULL, 0, &got) == (LONG)0xC0000004 && got > sizeof(SYSTEM_PROCESS_INFORMATION));
    IS("the list", !list(5, room, sizeof room, &got) && got < sizeof room);
    int me = 0, it = 0, idle = 0, threads = 0, all = 0, same = 0;
    const WCHAR *file = wcsrchr(want, '\\') + 1;
    for (SYSTEM_PROCESS_INFORMATION *i = (void *)room;; i = (void *)((char *)i + i->NextEntryOffset)) {
        DWORD number = (DWORD)(ULONG_PTR)i->UniqueProcessId;
        int named = i->ImageName.Buffer && i->ImageName.Length == 2 * wcslen(file) && !_wcsicmp(i->ImageName.Buffer, file);
        LONGLONG made; memcpy(&made, (char *)i + 32, 8);
        FILETIME now, a, b, k, us; GetSystemTimeAsFileTime(&now);
        LONGLONG old = ((LONGLONG)now.dwHighDateTime << 32 | now.dwLowDateTime) - made;
        all++; same += named;
        if (number == GetCurrentProcessId() || number == id) {
            SYSTEM_THREAD_INFORMATION *t = (void *)(i + 1);
            IS("the first thread in the list", i->NumberOfThreads >= 2 && (DWORD)(ULONG_PTR)t[0].ClientId.UniqueThread == (number == id ? first : GetCurrentThreadId()));
            IS("the time it started", old > 0 && old < 600000000);
            GetProcessTimes(number == id ? p : GetCurrentProcess(), &a, &b, &k, &us);
            LONGLONG apart = ((LONGLONG)a.dwHighDateTime << 32 | a.dwLowDateTime) - made;
            IS("the same as GetProcessTimes says", apart > -5000000 && apart < 5000000);
            IS("its memory", *(SIZE_T *)((char *)i + 56 + (sizeof(void *) == 8 ? 88 : 48)) > 100000);
        }
        if (number == GetCurrentProcessId() && named) {
            me = 1;
            SYSTEM_THREAD_INFORMATION *t = (void *)(i + 1);
            for (ULONG n = 0; n < i->NumberOfThreads; n++) if ((DWORD)(ULONG_PTR)t[n].ClientId.UniqueThread == GetCurrentThreadId() && (DWORD)(ULONG_PTR)t[n].ClientId.UniqueProcess == number) threads = 1;
        }
        if (number == id && named) it = 1;
        if (number == 0 && !i->ImageName.Buffer) idle = 1;
        if (!i->NextEntryOffset) break;
    }
    printf("%d processes in the list\n", all);
    // AION 2 allows a few of itself and takes any more as other clients: what Mast runs for itself isn't there.
    IS("this program is there twice, and no more", same == 2);
    IS("this process in it", me);
    IS("this thread in it", threads);
    IS("the other", it);
    IS("the one that idles", idle);
}

int main(int count, char **given) {
    if (count > 1 && !strcmp(given[1], "busy")) {
        HANDLE go = OpenEventA(SYNCHRONIZE, FALSE, "MastSpentEnd");
        busy(600);
        HANDLE thread = CreateThread(NULL, 0, wait_for_end, go, 0, NULL);
        SetEvent(OpenEventA(EVENT_MODIFY_STATE, FALSE, "MastSpentDone"));
        return WaitForSingleObject(thread, 20000);
    }
    double mine = used(GetCurrentProcess()), own = cycles(GetCurrentProcess());
    busy(500);
    mine = used(GetCurrentProcess()) - mine; own = cycles(GetCurrentProcess()) - own;
    printf("itself in 500 ms: %.0f ms, %.0f million cycles\n", mine, own);
    IS("its own time", mine > 250 && mine < 750);
    IS("its own cycles", own > 250 && own < 5000);
    giving_way();
    to_and_fro();

    HANDLE done = CreateEventA(NULL, FALSE, FALSE, "MastSpentDone"), end = CreateEventA(NULL, TRUE, FALSE, "MastSpentEnd");
    char line[MAX_PATH + 16], path[MAX_PATH];
    GetModuleFileNameA(NULL, path, sizeof path);
    snprintf(line, sizeof line, "\"%s\" busy", path);
    STARTUPINFOA s = { .cb = sizeof s }; PROCESS_INFORMATION p;
    IS("another process", CreateProcessA(NULL, line, NULL, NULL, FALSE, 0, NULL, NULL, &s, &p));
    IS("it is done", !WaitForSingleObject(done, 20000));
    double its = used(p.hProcess), theirs = cycles(p.hProcess);
    HANDLE again = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, p.dwProcessId);
    double opened = cycles(again);
    printf("another, busy for 600 ms: %.0f ms, %.0f million cycles, and by its number %.0f\n", its, theirs, opened);
    IS("another's time", its > 300 && its < 3000);
    IS("another's cycles", theirs > 300 && theirs < 10000);
    IS("the same by its number", opened >= theirs);
    HANDLE thread = CreateThread(NULL, 0, wait_for_end, end, 0, NULL);
    names(p.hProcess, p.dwProcessId, p.dwThreadId, path);
    SetEvent(end);
    IS("our other thread ended", !WaitForSingleObject(thread, 20000));
    CloseHandle(thread);
    WaitForSingleObject(p.hProcess, 20000);
    IS("one that ended", used(p.hProcess) >= 0 && cycles(p.hProcess) >= 0);
    printf("spent: %d checks, %d failed\n", checks, failed);
    return failed != 0;
}
