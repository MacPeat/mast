// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// bridged [CODE]: uses the bridge of ios/test/engine.c, together with a program that it starts, and ends while a thread waits in there.

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

typedef struct Object { const void *const *methods; int own; } Object;
__declspec(dllimport) int Count(void), FromThread(int (*function)(int), int value), ByObject(Object *object, int value), IsWaiting(void);
__declspec(dllimport) void WaitForEver(void);

static DWORD first;
static int twice(int value) { return GetCurrentThreadId() == first ? -1 : 2 * value; }
static HRESULT WINAPI query(Object *o, const GUID *id, void **to) { *to = NULL; return E_NOINTERFACE; }
static ULONG WINAPI same(Object *o) { return 1; }
static int WINAPI add(Object *o, int value) { return o->own + value; }
static const void *const methods[] = {query, same, same, add};
static DWORD WINAPI waits(void *unused) { WaitForEver(); return 0; }

int main(int count, char **arguments) {
    Object object = {methods, 40};
    int of_all = Count(), from_thread, by_object;
    first = GetCurrentThreadId();
    from_thread = FromThread(twice, 21);
    by_object = ByObject(&object, 2);
    printf("%s: call %d, %d from a thread, %d by an object.\n", count > 1 ? "Its child" : "A bridge", of_all, from_thread, by_object);
    fflush(stdout);
    CreateThread(0, 0, waits, 0, 0, 0);
    while (!IsWaiting()) Sleep(1);
    if (count > 1) ExitProcess(atoi(arguments[1]));
    char line[MAX_PATH + 8];
    STARTUPINFOA how = {sizeof how};
    PROCESS_INFORMATION child;
    DWORD code = 0;
    GetModuleFileNameA(0, arguments[0] = line + 1, MAX_PATH);
    line[0] = '"';
    strcat(line, "\" 9");
    if (CreateProcessA(0, line, 0, 0, FALSE, 0, 0, 0, &how, &child)) { WaitForSingleObject(child.hProcess, INFINITE); GetExitCodeProcess(child.hProcess, &code); }
    printf("The child ended with %lu, and this is call %d.\n", code, Count());
    fflush(stdout);
    ExitProcess(3);
}
