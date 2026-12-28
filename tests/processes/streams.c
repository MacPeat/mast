// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// What a program can ask and set of pipes without a name: those of CreatePipe, and the streams it was started with, which run.sh
// gives as pipes of the Mac's. Node.js asks for the state of its output, and wrote nothing when that failed.
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <winternl.h>
static int wrong;
#define CHECK(x) do { if (!(x)) { wrong++; fprintf(stderr, "streams.c:%d: %s (error %lu)\n", __LINE__, #x, GetLastError()); } } while (0)
typedef struct { ULONG type, way, most, instances, in, readable, out, room, state, end; } LOCAL;
static NTSTATUS(NTAPI *query)(HANDLE, IO_STATUS_BLOCK *, void *, ULONG, int);

static void pipe_state(HANDLE h, DWORD end) {
    DWORD mode = 77, flags = 77, most = 77, count = 77, in = 0, out = 0, n;
    CHECK(GetFileType(h) == FILE_TYPE_PIPE);
    CHECK(GetNamedPipeInfo(h, &flags, &out, &in, &most) && flags == (end | PIPE_TYPE_BYTE) && in && out && most == 1);
    CHECK(GetNamedPipeHandleStateA(h, &mode, &count, NULL, NULL, NULL, 0) && mode == 0 && count == 1);
    mode = PIPE_READMODE_BYTE | PIPE_WAIT;
    CHECK(SetNamedPipeHandleState(h, &mode, NULL, NULL));
    // It has no messages to read by.
    mode = PIPE_READMODE_MESSAGE;
    SetLastError(0);
    CHECK(!SetNamedPipeHandleState(h, &mode, NULL, NULL) && GetLastError() == ERROR_INVALID_PARAMETER);
    IO_STATUS_BLOCK io;
    LOCAL all;
    memset(&all, 77, sizeof all);
    n = query(h, &io, &all, sizeof all, 24);
    CHECK(n == 0 && all.type == 0 && all.state == 3 && all.end == end && all.out == all.room && all.instances == 1);
    CHECK(all.way == 0);
    CHECK((ULONG)query(h, &io, &all, 8, 24) == 0xC0000004);
    ULONG two[2] = {7, 7};
    CHECK(query(h, &io, two, sizeof two, 23) == 0 && two[0] == 0 && two[1] == 0);
}
static DWORD WINAPI writes_later(void *w) {
    DWORD n;
    Sleep(150);
    WriteFile(w, "late", 4, &n, NULL);
    Sleep(150);
    CloseHandle(w);
    return 0;
}
struct wait { HANDLE from; DWORD size; BOOL done; DWORD error; };
static DWORD WINAPI reads_until(void *p) {
    struct wait *it = p;
    char b[4];
    DWORD n;
    it->done = ReadFile(it->from, b, it->size, &n, NULL);
    it->error = GetLastError();
    return 0;
}
// All instances of a pipe carry what the first one said, whatever the others ask for: both ends have to read the same.
static void one_type(void) {
    static const struct { DWORD first, second, server, client; } kinds[] = {
        { PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE, PIPE_TYPE_BYTE | PIPE_READMODE_BYTE, PIPE_SERVER_END | PIPE_TYPE_MESSAGE, PIPE_TYPE_MESSAGE },
        { PIPE_TYPE_BYTE, PIPE_TYPE_MESSAGE, PIPE_SERVER_END, 0 } };
    for (int i = 0; i < 2; i++) {
        char name[64], b[64];
        sprintf(name, "\\\\.\\pipe\\streams-%lu-%d", GetCurrentProcessId(), i);
        HANDLE one = CreateNamedPipeA(name, PIPE_ACCESS_DUPLEX | FILE_FLAG_FIRST_PIPE_INSTANCE, kinds[i].first, PIPE_UNLIMITED_INSTANCES, 0, 0, 0, NULL);
        HANDLE two = CreateNamedPipeA(name, PIPE_ACCESS_DUPLEX, kinds[i].second, PIPE_UNLIMITED_INSTANCES, 0, 0, 0, NULL);
        HANDLE ends[2] = { one, two }, clients[2];
        CHECK(one != INVALID_HANDLE_VALUE && two != INVALID_HANDLE_VALUE);
        for (int k = 0; k < 2; k++) {
            DWORD flags = 9, n = 0;
            CHECK(GetNamedPipeInfo(ends[k], &flags, NULL, NULL, NULL) && flags == kinds[i].server);
            clients[k] = CreateFileA(name, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
            CHECK(clients[k] != INVALID_HANDLE_VALUE && GetNamedPipeInfo(clients[k], &flags, NULL, NULL, NULL) && flags == kinds[i].client);
            CHECK(ConnectNamedPipe(ends[k], NULL) || GetLastError() == ERROR_PIPE_CONNECTED);
            CHECK(WriteFile(clients[k], "\xEA\xDC\1\0\0", 6, &n, NULL) && n == 6);
            CHECK(ReadFile(ends[k], b, sizeof b, &n, NULL) && n == 6 && !memcmp(b, "\xEA\xDC\1\0\0", 6));
            CHECK(WriteFile(ends[k], "back", 4, &n, NULL) && n == 4);
            CHECK(ReadFile(clients[k], b, sizeof b, &n, NULL) && n == 4 && !memcmp(b, "back", 4));
        }
        for (int k = 0; k < 2; k++) CloseHandle(clients[k]), CloseHandle(ends[k]);
    }
}

int main(void) {
    query = (void *)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQueryInformationFile");
    HANDLE r, w, file;
    DWORD n = 0, mode;
    char b[16] = {0};
    CHECK(CreatePipe(&r, &w, NULL, 0));
    pipe_state(r, PIPE_SERVER_END);
    pipe_state(w, PIPE_CLIENT_END);
    // Without waiting an empty pipe says so, and one with something gives it.
    mode = PIPE_NOWAIT;
    CHECK(SetNamedPipeHandleState(r, &mode, NULL, NULL));
    mode = 0;
    CHECK(GetNamedPipeHandleStateA(r, &mode, NULL, NULL, NULL, NULL, 0) && mode == PIPE_NOWAIT);
    CHECK(!ReadFile(r, b, sizeof b, &n, NULL) && GetLastError() == ERROR_NO_DATA && n == 0);
    CHECK(WriteFile(w, "abc", 3, &n, NULL) && n == 3);
    IO_STATUS_BLOCK io;
    LOCAL all;
    CHECK(query(r, &io, &all, sizeof all, 24) == 0 && all.readable == 3);
    CHECK(ReadFile(r, b, sizeof b, &n, NULL) && n == 3 && !memcmp(b, "abc", 3));
    CloseHandle(w);
    CHECK(!ReadFile(r, b, sizeof b, &n, NULL) && GetLastError() == ERROR_BROKEN_PIPE);
    CloseHandle(r);
    // A read of nothing waits for something, and then for the end.
    CHECK(CreatePipe(&r, &w, NULL, 0));
    HANDLE late = CreateThread(NULL, 0, writes_later, w, 0, NULL);
    DWORD begun = GetTickCount();
    CHECK(ReadFile(r, b, 0, &n, NULL) && n == 0 && GetTickCount() - begun >= 100);
    CHECK(PeekNamedPipe(r, NULL, 0, NULL, &n, NULL) && n == 4);
    CHECK(ReadFile(r, b, 0, &n, NULL) && ReadFile(r, b, sizeof b, &n, NULL) && n == 4);
    CHECK(!ReadFile(r, b, 0, &n, NULL) && GetLastError() == ERROR_BROKEN_PIPE);
    CloseHandle(late);
    CloseHandle(r);
    // CancelSynchronousIo ends a read that waits, of a pipe without a name and of one with.
    for (int named = 0; named < 2; named++) for (int size = 0; size < 2; size++) {
        if (named) {
            r = CreateNamedPipeA("\\\\.\\pipe\\mast-streams", PIPE_ACCESS_DUPLEX, 0, 1, 0, 0, 0, NULL);
            w = CreateFileA("\\\\.\\pipe\\mast-streams", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
        } else CHECK(CreatePipe(&r, &w, NULL, 0));
        struct wait it = {r, (DWORD)size, 1, 0};
        HANDLE waits = CreateThread(NULL, 0, reads_until, &it, 0, NULL);
        Sleep(100);
        CHECK(WaitForSingleObject(waits, 0) == WAIT_TIMEOUT);
        CHECK(CancelSynchronousIo(waits));
        CHECK(WaitForSingleObject(waits, 5000) == WAIT_OBJECT_0 && !it.done && it.error == ERROR_OPERATION_ABORTED);
        // The pipe is as it was.
        CHECK(WriteFile(w, "on", 2, &n, NULL) && ReadFile(r, b, sizeof b, &n, NULL) && n == 2);
        CloseHandle(waits); CloseHandle(r); CloseHandle(w);
    }
    CHECK(!CancelSynchronousIo(GetCurrentThread()) && GetLastError() == ERROR_NOT_FOUND);
    one_type();
    // A file is no pipe.
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, sizeof path);
    file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    mode = 0;
    CHECK(!SetNamedPipeHandleState(file, &mode, NULL, NULL));
    CHECK(!GetNamedPipeInfo(file, NULL, NULL, NULL, NULL));
    CHECK(query(file, &io, &all, sizeof all, 24) != 0);
    CloseHandle(file);
    pipe_state(GetStdHandle(STD_INPUT_HANDLE), PIPE_SERVER_END);
    pipe_state(GetStdHandle(STD_OUTPUT_HANDLE), PIPE_CLIENT_END);
    CHECK(ReadFile(GetStdHandle(STD_INPUT_HANDLE), b, sizeof b, &n, NULL) && n == 2 && !memcmp(b, "in", 2));
    CHECK(!ReadFile(GetStdHandle(STD_INPUT_HANDLE), b, 0, &n, NULL) && GetLastError() == ERROR_BROKEN_PIPE);
    CHECK(!PeekNamedPipe(GetStdHandle(STD_INPUT_HANDLE), NULL, 0, NULL, &n, NULL) && GetLastError() == ERROR_BROKEN_PIPE);
    printf("streams: %d wrong\n", wrong);
    return wrong != 0;
}
