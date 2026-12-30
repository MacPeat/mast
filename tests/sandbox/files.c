// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// tests/sandbox/files.c: a program under `mast run --sandbox`, with a folder that the user granted as F:. See files.sh, which looks
// at what the Mac refuses.

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int checks, failed;
#define CHECK(x, ...) do { checks++; if (!(x)) { failed++; printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf(", error %lu\n", GetLastError()); } } while (0)
static int reads(const char *path) {
    char text[16] = "";
    DWORD n = 0;
    HANDLE f = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    ReadFile(f, text, 15, &n, NULL);
    CloseHandle(f);
    return n > 0;
}
static int writes(const char *path) {
    DWORD n = 0;
    HANDLE f = CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    WriteFile(f, "text", 4, &n, NULL);
    CloseHandle(f);
    return n == 4 && DeleteFileA(path);
}
#define NATIVE(name, type) __declspec(dllimport) int WINAPI name(type);
NATIVE(NativeRead, const char *) NATIVE(NativeWrite, const char *) NATIVE(NativeList, const char *) NATIVE(NativeStart, const char *) NATIVE(NativeSignal, int)
__declspec(dllimport) int WINAPI NativeApp(char *, int);
__declspec(dllimport) int WINAPI NativeLooks(void);
__declspec(dllimport) int WINAPI NativeAnswer(void);
// What macOS says to code that asks it past Mast; the paths come from files.sh. Without the sandbox it says yes to all of these.
static void natively(int boxed) {
    char secret[1024] = "", beside[1024], granted[1024] = "", home[1024] = "", number[32] = "";
    GetEnvironmentVariableA("SECRET", secret, sizeof secret);
    GetEnvironmentVariableA("GRANTED", granted, sizeof granted);
    GetEnvironmentVariableA("USERS_HOME", home, sizeof home);
    GetEnvironmentVariableA("OTHER_PROCESS", number, sizeof number);
    sprintf(beside, "%s.new", secret);
    int no = boxed ? 1 : 0; // EPERM
    CHECK(*secret && NativeRead(secret) == no, "a file of the user's: %d", NativeRead(secret));
    CHECK(NativeWrite(beside) == no, "a new one beside it: %d", NativeWrite(beside));
    CHECK(NativeList(home) == no, "the home folder: %d", NativeList(home));
    CHECK(NativeStart("/usr/bin/true") == no, "a program of the Mac's: %d", NativeStart("/usr/bin/true"));
    CHECK(NativeSignal(atoi(number)) == no, "a signal to another process: %d", NativeSignal(atoi(number)));
    CHECK(NativeRead(granted) == 0, "what the user granted: %d", NativeRead(granted));
    CHECK(NativeRead("/System/Library/CoreServices/SystemVersion.plist") == 0, "macOS itself");
}
// The app of the Mac's that this process runs from, which AppKit looks into for all it shows. APART says that it is a copy of the
// framework's, see host/home.c.
static void own_app(int boxed, int apart) {
    char app[1024] = "", path[1100];
    CHECK(NativeApp(app, sizeof app), "the app's bundle");
    sprintf(path, "%s/Contents/Info.plist", app);
    CHECK(NativeRead(path) == 0, "%s: %d", path, NativeRead(path));
    CHECK(!apart == !strstr(app, "/apart/"), "where it is: %s", app);
    if (!boxed) return;
    sprintf(path, "%s/Contents/new", app);
    CHECK(NativeWrite(path) == 1, "a new file in it: %d", NativeWrite(path));
    if (!apart) return;
    sprintf(path, "%s/../mast-host-game.app/Contents/Info.plist", app);
    CHECK(NativeRead(path) == 1, "the app beside it: %d", NativeRead(path));
    sprintf(path, "%s/../new", app);
    CHECK(NativeWrite(path) == 1, "a new file beside it: %d", NativeWrite(path));
}
int main(int count, char **words) {
    if (count == 2 && !strcmp(words[1], "box")) {
        NativeAnswer();
        CHECK(MessageBoxW(NULL, L"It goes away by itself.", L"In the sandbox", MB_OKCANCEL | MB_ICONWARNING) == IDOK, "a message box");
        CHOOSECOLORW c = { sizeof c };
        COLORREF own[16] = {0};
        c.lpCustColors = own;
        c.rgbResult = RGB(10, 200, 30);
        c.Flags = CC_RGBINIT;
        NativeAnswer();
        CHECK(ChooseColorW(&c) && c.rgbResult == RGB(10, 200, 30), "a choice of colours: %lx", c.rgbResult);
        printf("sandbox, %d bits, boxes: %d checks, %d failed\n", (int)sizeof(void *) * 8, checks, failed);
        return failed;
    }
    int child = count == 2 && !strcmp(words[1], "child");
    char how[8] = "", apart[8] = "";
    GetEnvironmentVariableA("BOXED", how, sizeof how);
    GetEnvironmentVariableA("APART", apart, sizeof apart);
    natively(*how == '1');
    own_app(*how == '1', *apart == '1');
    CHECK(writes("C:\\in the container.txt"), "the container");
    CHECK(writes("D:\\beside the program.txt"), "the program's own folder");
    CHECK(reads("F:\\granted.txt") && writes("F:\\new.txt"), "a folder that the user granted");
    char temp[MAX_PATH], name[MAX_PATH];
    CHECK(GetTempPathA(sizeof temp, temp) && GetTempFileNameA(temp, "a", 0, name) && writes(name), "temporary files");
    HWND h = CreateWindowA("STATIC", "in the sandbox", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 10, 10, 200, 100, NULL, NULL, NULL, NULL);
    CHECK(h != NULL, "a window");
    HDC dc = GetDC(h);
    HFONT font = CreateFontA(-20, 0, 0, 0, 400, 0, 0, 0, 0, 0, 0, 0, 0, "Segoe UI");
    SelectObject(dc, font);
    SIZE size = {0};
    CHECK(GetTextExtentPoint32A(dc, "text", 4, &size) && size.cx > 10, "a font");
    ReleaseDC(h, dc);
    CHECK(NativeLooks() == 0, "what AppKit shows: %d", NativeLooks());
    DestroyWindow(h);
    // From a copy it starts no other program yet: the sandbox lets it start what is in the framework, and mast-host isn't started from there.
    if (!child && *apart != '1') {
        char path[MAX_PATH], line[MAX_PATH + 16];
        STARTUPINFOA si = { sizeof si };
        PROCESS_INFORMATION pi;
        DWORD code = 99;
        GetModuleFileNameA(NULL, path, sizeof path);
        sprintf(line, "\"%s\" child", path);
        CHECK(CreateProcessA(NULL, line, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi), "a child");
        WaitForSingleObject(pi.hProcess, 60000);
        GetExitCodeProcess(pi.hProcess, &code);
        CHECK(code == 0, "the child's own checks, %lu", code);
    }
    printf("sandbox, %d bits%s: %d checks, %d failed\n", (int)sizeof(void *) * 8, child ? ", a child" : "", checks, failed);
    return failed;
}
