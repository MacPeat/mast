// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// windowed: a window whose color says how far it is, and what the person in ios/test/main.c does to it. It says what it hears.

#include <stdio.h>
#include <windows.h>

__declspec(dllimport) int Layer(HWND window);

static COLORREF color = RGB(204, 0, 0);
static void next(HWND window, COLORREF to) { color = to; InvalidateRect(window, 0, FALSE); }

static LRESULT CALLBACK hears(HWND window, UINT what, WPARAM w, LPARAM l) {
    switch (what) {
    case WM_PAINT: {
        PAINTSTRUCT p;
        RECT all;
        HBRUSH brush = CreateSolidBrush(color);
        BeginPaint(window, &p);
        GetClientRect(window, &all);
        FillRect(p.hdc, &all, brush);
        TextOutA(p.hdc, 10, 10, "text", 4);
        EndPaint(window, &p);
        DeleteObject(brush);
        return 0;
    }
    case WM_LBUTTONDOWN: printf("Down at %d, %d.\n", (short)LOWORD(l), (short)HIWORD(l)); return 0;
    case WM_LBUTTONUP: printf("Up.\n"); next(window, RGB(0, 204, 0)); return 0;
    case WM_MOUSEWHEEL: printf("The wheel: %d.\n", (short)HIWORD(w)); return 0;
    case WM_KEYDOWN: if (w != VK_SHIFT) printf("Key %02X", (unsigned)w); return 0;
    case WM_CHAR:
        printf(", which makes %c.\n", (int)w);
        if (w == 'M') printf("The answer is %d.\n", MessageBoxW(window, L"Go on?", L"A question", MB_YESNO));
        if (w == 'M') next(window, RGB(0, 0, 204));
        return 0;
    case WM_EXITSIZEMOVE: case WM_SIZE: return 0;
    case WM_CLOSE: {
        RECT at;
        GetWindowRect(window, &at);
        POINT client = {0, 0};
        ClientToScreen(window, &client);
        printf("Closed at %ld, %ld. Its layer is %d wide.\n", client.x, client.y, Layer(window));
        DestroyWindow(window);
        return 0;
    }
    case WM_DESTROY: PostQuitMessage(5); return 0;
    }
    return DefWindowProcA(window, what, w, l);
}

int main(void) {
    WNDCLASSA c = {.lpfnWndProc = hears, .hInstance = GetModuleHandleA(0), .lpszClassName = "windowed", .hCursor = LoadCursor(0, IDC_ARROW)};
    RECT size = {0, 0, 300, 200};
    RegisterClassA(&c);
    AdjustWindowRect(&size, WS_OVERLAPPEDWINDOW, FALSE);
    HWND window = CreateWindowA("windowed", "windowed", WS_OVERLAPPEDWINDOW, 100 + size.left, 100 + size.top, size.right - size.left, size.bottom - size.top, 0, 0, c.hInstance, 0);
    printf("The layer is %d wide.\n", Layer(window));
    ShowWindow(window, SW_SHOW);
    MSG m;
    while (GetMessageA(&m, 0, 0, 0) > 0) { TranslateMessage(&m); DispatchMessageA(&m); fflush(stdout); }
    return (int)m.wParam;
}
