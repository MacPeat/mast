// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

#include <windows.h>
__declspec(dllimport) int helper(void);
__declspec(dllimport) LONG WINAPI NtResetWriteWatch(HANDLE, void *, SIZE_T);
int main(void) { UserHandleGrantAccess(0, 0, 0); NtResetWriteWatch(GetCurrentProcess(), 0, 0); return helper(); }
