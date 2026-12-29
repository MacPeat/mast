// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// Smaller DLLs of Windows, and Mast's shader compiler where the program's own can't run. LINKED makes a program that is linked to that one.
#include <windows.h>
#include <stdio.h>
#define CHECK(x) do { checks++; if (!(x)) { failed++; printf("  %d: %s\n", __LINE__, #x); } } while (0)
#ifdef LINKED
__declspec(dllimport) HRESULT WINAPI D3DCreateBlob(SIZE_T, void **);
int main(void) { void *b = 0; HRESULT r = D3DCreateBlob(4, &b); printf("linked: %08lx %d\n", r, b != 0); return 0; }
#else
static int checks, failed;
typedef BOOL (WINAPI *Digest)(HANDLE, DWORD, BOOL (WINAPI *)(void *, BYTE *, DWORD), void *);
typedef struct { ULONGLONG hash, size; int left; } Sum;
static BOOL WINAPI add(void *p, BYTE *b, DWORD n) {
    Sum *s = p;
    if (s->left-- == 0) return FALSE;
    for (DWORD i = 0; i < n; i++) s->hash = (s->hash ^ b[i]) * 0x100000001B3ull;
    s->size += n;
    return TRUE;
}
static DWORD WINAPI changed(void *context) { (void)context; return 0; }
static int digest(const char *file) {
    Digest f = (Digest)GetProcAddress(LoadLibraryA("imagehlp.dll"), "ImageGetDigestStream");
    if (!f) { puts("no ImageGetDigestStream"); return 1; }
    HANDLE h = CreateFileA(file, GENERIC_READ, 1, 0, 3, 0, 0);
    for (DWORD level = 0; level < 8; level++) {
        Sum s = {0xCBF29CE484222325ull, 0, -1};
        BOOL r = f(h, level, add, &s);
        printf("%lu: %d %016llx %llu\n", level, r, s.hash, s.size);
    }
    Sum s = {0, 0, 1};
    BOOL stopped = f(h, 7, add, &s), bad = f(h, 8, add, &s); DWORD e = GetLastError();
    printf("stopped: %d, bad level: %d %lu", stopped, bad, e);
    printf(", no handle: %d\n", f(0, 0, add, &s));
    return 0;
}
int main(int argc, char **argv) {
    char exe[MAX_PATH], text[2 * MAX_PATH], path[MAX_PATH];
    GetModuleFileNameA(0, exe, sizeof exe);
    // Started for a link: says what came.
    if (argc > 2 && !strcmp(argv[1], "link")) { FILE *f = fopen("link.txt", "a"); fprintf(f, "%s\n", argv[2]); fclose(f); return 0; }
    if (argc > 2 && !strcmp(argv[1], "digest")) return digest(argv[2]);
    if (argc > 1 && !strcmp(argv[1], "compiler")) {
        // By name, by path, and again; the one that couldn't run isn't left behind.
        HMODULE m = LoadLibraryA("d3dcompiler_47.dll"), n;
        CHECK(m != 0);
        CHECK(GetProcAddress(m, "D3DCompile") != 0);
        GetModuleFileNameA(m, path, sizeof path);
        CHECK(strstr(path, "ystem32") != 0 || strstr(path, "ysWOW64") != 0);
        CHECK(GetModuleHandleA("d3dcompiler_47.dll") == m);
        strcpy(text, exe); strcpy(strrchr(text, '\\') + 1, "d3dcompiler_47.dll");
        n = LoadLibraryA(text);
        CHECK(n == m);
        // Mast has none of this version, so the error stays.
        SetLastError(0);
        CHECK(!LoadLibraryA("d3dcompiler_46.dll") && GetLastError() == ERROR_PROC_NOT_FOUND);
    } else {
        // A link of a kind that this program opens.
        HKEY k;
        CHECK(!RegCreateKeyA(HKEY_CURRENT_USER, "Software\\Classes\\mastlink", &k) && !RegSetValueExA(k, "URL Protocol", 0, REG_SZ, (BYTE *)"", 1));
        snprintf(text, sizeof text, "\"%s\" link \"%%1\"", exe);
        CHECK(!RegSetValueA(HKEY_CURRENT_USER, "Software\\Classes\\mastlink\\shell\\open\\command", REG_SZ, text, 0));
        DeleteFileA("link.txt");
        static const char *const lines[] = {"rundll32.exe url.dll,FileProtocolHandler mastlink://one/a,b?c=d&e=%20", "rundll32 url.dll,OpenURL \"mastlink://two\"", "rundll32 url,FileProtocolHandlerA  mastlink://three "};
        for (int i = 0; i < 3; i++) {
            STARTUPINFOA s = {sizeof s}; PROCESS_INFORMATION p;
            strcpy(text, lines[i]);
            BOOL r = CreateProcessA(0, text, 0, 0, FALSE, 0, 0, 0, &s, &p);
            CHECK(r);
            if (r) { CHECK(WaitForSingleObject(p.hProcess, 20000) == 0); CloseHandle(p.hProcess); CloseHandle(p.hThread); }
            // The program that it starts may still be at it.
            int n = 0;
            for (int t = 0; t < 100 && n <= i; t++) { n = 0; FILE *f = fopen("link.txt", "r"); if (f) { int c; while ((c = fgetc(f)) != EOF) n += c == '\n'; fclose(f); } if (n <= i) Sleep(50); }
            CHECK(n == i + 1);
        }
        BOOL (WINAPI *offline)(DWORD) = (void *)GetProcAddress(LoadLibraryA("url.dll"), "InetIsOffline");
        CHECK(offline && (offline(0) == 0 || offline(0) == 1));
        // The class of a gamepad from the DLL that Windows has it in.
        HRESULT (WINAPI *get)(void *, void ***) = (void *)GetProcAddress(LoadLibraryA("Windows.Gaming.Input.dll"), "DllGetActivationFactory");
        HMODULE rt = LoadLibraryA("combase.dll");
        HRESULT (WINAPI *make)(const WCHAR *, UINT32, void **) = (void *)GetProcAddress(rt, "WindowsCreateString");
        HRESULT (WINAPI *begin)(int) = (void *)GetProcAddress(rt, "RoInitialize");
        void *name = 0, **factory = 0;
        begin(1); make(L"Windows.Gaming.Input.RawGameController", 38, &name);
        CHECK(get && get(name, &factory) == 0 && factory != 0);
        if (factory) ((ULONG (WINAPI *)(void *))((void **)*factory)[2])(factory);
        // The notices of an app that is suspended.
        HMODULE state = LoadLibraryA("api-ms-win-core-psm-appnotify-l1-1-0.dll");
        ULONG (WINAPI *reg)(void *, void *, void **) = (void *)GetProcAddress(state, "RegisterAppStateChangeNotification");
        void (WINAPI *leave)(void *) = (void *)GetProcAddress(state, "UnregisterAppStateChangeNotification");
        void *r = 0;
        CHECK(reg && leave && reg((void *)changed, 0, &r) == 0 && r != 0);
        CHECK(reg && reg(0, 0, &r) == ERROR_INVALID_PARAMETER);
        if (leave) leave(r);
        // LoadIconMetric by its number.
        HRESULT (WINAPI *icon)(HINSTANCE, const WCHAR *, int, HICON *) = (void *)GetProcAddress(LoadLibraryA("comctl32.dll"), (char *)380);
        HICON i = 0;
        CHECK(icon && icon(0, (const WCHAR *)IDI_ERROR, 1, &i) == 0 && i != 0);
        CHECK((void *)icon == (void *)GetProcAddress(GetModuleHandleA("comctl32.dll"), "LoadIconMetric"));
    }
    printf("system: %d checks, %d failed\n", checks, failed);
    return failed != 0;
}
#endif
