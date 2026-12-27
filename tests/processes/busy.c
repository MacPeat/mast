// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// A program that has done much before it starts others, as Steam has: the runtime's working memory holds what is left of that. One that
// is new has empty memory there, which hides a list without an end. 0 if all that it starts run.
#include <windows.h>
#include <stdio.h>
int main(int n, char **v) {
    if (n > 1) return 7;
    static WCHAR line[32000], me[MAX_PATH];
    PROCESS_INFORMATION p; STARTUPINFOW si = { sizeof si };
    for (int i = 0; i < 31999; i++) line[i] = L'0' + i % 10;
    line[31999] = 0;
    // Long texts of all kinds, so that the runtime's working memory isn't empty any more.
    for (int i = 0; i < 20; i++) { WCHAR w[32000]; lstrcpyW(w, line); CreateProcessW(NULL, w, NULL, NULL, FALSE, 0, NULL, NULL, &si, &p); SetEnvironmentVariableW(L"LONG", line); GetFileAttributesW(line); OutputDebugStringW(line); }
    SetEnvironmentVariableW(L"LONG", NULL);
    GetModuleFileNameW(NULL, me, MAX_PATH);
    int good = 0;
    for (int i = 0; i < 10; i++) {
        WCHAR w[600]; wsprintfW(w, L"\"%s\" child", me);
        DWORD code = 0;
        if (CreateProcessW(NULL, w, NULL, NULL, FALSE, 0, NULL, NULL, &si, &p)) { WaitForSingleObject(p.hProcess, 20000); GetExitCodeProcess(p.hProcess, &code); good += code == 7; }
    }
    printf("%d of 10 programs started\n", good);
    return good != 10;
}
