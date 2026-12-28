// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
// Both names of a stub, and a service that is a stub only for 32-bit programs.
#include <windows.h>
__declspec(dllimport) LONG WINAPI NtAlertThread(HANDLE);
__declspec(dllimport) LONG WINAPI ZwAlertThread(HANDLE);
__declspec(dllimport) LONG WINAPI NtCreateUserProcess(HANDLE *, HANDLE *, DWORD, DWORD, void *, void *, DWORD, DWORD, void *, void *, void *);
int main(void) {
    return NtAlertThread(0) || ZwAlertThread(0) ||
        NtCreateUserProcess(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
