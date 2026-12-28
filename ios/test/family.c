// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// family: starts itself again in several ways, as programs of its own that run at the same time, and says how each of them ended.

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

static char self[MAX_PATH];

static int start(const char *arguments, DWORD how, HANDLE output, PROCESS_INFORMATION *p) {
    char line[MAX_PATH + 100];
    STARTUPINFOA s = {.cb = sizeof s};
    if (output) {
        s.dwFlags = STARTF_USESTDHANDLES;
        s.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
        s.hStdOutput = output;
        s.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    }
    sprintf(line, "\"%s\" %s", self, arguments);
    if (CreateProcessA(self, line, 0, 0, output != 0, how, 0, 0, &s, p)) return 1;
    printf("%s doesn't start: %lu.\n", arguments, GetLastError());
    return 0;
}
static DWORD end_of(PROCESS_INFORMATION *p) {
    DWORD code = 0;
    if (WaitForSingleObject(p->hProcess, 60000)) puts("A program doesn't end.");
    GetExitCodeProcess(p->hProcess, &code);
    CloseHandle(p->hThread);
    CloseHandle(p->hProcess);
    return code;
}
static DWORD WINAPI counts(void *unused) { for (volatile LONG n = 0;; n++); }

static int child(const char *name) {
    // Each waits for the other's event, so it takes both of them at once.
    if (!strcmp(name, "left") || !strcmp(name, "right")) {
        int left = *name == 'l';
        HANDLE mine = CreateEventA(0, 1, 0, left ? "left" : "right"), other = CreateEventA(0, 1, 0, left ? "right" : "left");
        SetEvent(mine);
        return WaitForSingleObject(other, 60000) ? 1 : left ? 10 : 11;
    }
    if (!strcmp(name, "says")) { puts("a child's line"); return 12; }
    if (!strcmp(name, "parent")) {
        PROCESS_INFORMATION p;
        return start("grandchild", 0, 0, &p) ? end_of(&p) + 1 : 1;
    }
    if (!strcmp(name, "grandchild")) return 13;
    if (!strcmp(name, "endless")) {
        CreateThread(0, 0, counts, 0, 0, 0);
        SetEvent(OpenEventA(EVENT_MODIFY_STATE, 0, "it runs"));
        Sleep(INFINITE);
    }
    return 1;
}

int main(int count, char **arguments) {
    PROCESS_INFORMATION p, q;
    GetModuleFileNameA(0, self, sizeof self);
    if (count > 1) return child(arguments[1]);

    if (start("left", 0, 0, &p) && start("right", 0, 0, &q)) {
        printf("Three programs: %s.\n", p.dwProcessId != q.dwProcessId && p.dwProcessId != GetCurrentProcessId() ? "three ids" : "too few ids");
        DWORD left = end_of(&p), right = end_of(&q);
        printf("Two at once: %lu and %lu.\n", left, right);
    }

    SECURITY_ATTRIBUTES inherited = {sizeof inherited, 0, 1};
    HANDLE reads, writes;
    CreatePipe(&reads, &writes, &inherited, 0);
    SetHandleInformation(reads, HANDLE_FLAG_INHERIT, 0);
    if (start("says", 0, writes, &p)) {
        char text[100];
        DWORD size = 0, all = 0;
        CloseHandle(writes);
        // The pipe ends when the child's end of it is closed, which only happens if nothing of the child is left.
        while (all < sizeof text - 1 && ReadFile(reads, text + all, sizeof text - 1 - all, &size, 0) && size) all += size;
        text[all] = 0;
        text[strcspn(text, "\r\n")] = 0;
        DWORD code = end_of(&p);
        printf("Through a pipe: \"%s\", %lu.\n", text, code);
    }

    if (start("parent", 0, 0, &p)) printf("A child of a child: %lu.\n", end_of(&p));

    if (start("grandchild", CREATE_SUSPENDED, 0, &p)) {
        DWORD waited = WaitForSingleObject(p.hProcess, 50);
        ResumeThread(p.hThread);
        DWORD code = end_of(&p);
        printf("Suspended: %s, %lu.\n", waited == WAIT_TIMEOUT ? "it waits" : "it runs", code);
    }

    HANDLE runs = CreateEventA(0, 0, 0, "it runs");
    for (int i = 0; i < 10; i++) {
        if (!start("endless", 0, 0, &p)) break;
        if (WaitForSingleObject(runs, 60000)) puts("A program doesn't begin.");
        TerminateProcess(p.hProcess, 20 + i);
        DWORD code = end_of(&p);
        if (code != 20 + i) printf("Ended by force: %lu.\n", code);
    }
    puts("Ten ended by force.");
    return 9;
}
