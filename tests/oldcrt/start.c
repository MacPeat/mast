// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// A program without mingw's own startup that imports one of the oldest C runtimes, as those of the nineties do: its arguments, its
// standard files, which are data of the DLL, a file, and the way out through a function of atexit.
// No headers: they have a newer runtime's names for the DLL's data.
__declspec(dllimport) void *__stdcall GetModuleHandleA(const char *);
__declspec(dllimport) void *__stdcall GetProcAddress(void *, const char *);
typedef struct { char *at; int left; char *base; int flag, file, one, size; char *name; } File;
typedef int (*Compare)(const void *, const void *);
#define API __declspec(dllimport)
API int printf(const char *, ...); API int fprintf(File *, const char *, ...); API int sprintf(char *, const char *, ...);
API File *fopen(const char *, const char *); API int fclose(File *); API unsigned fread(void *, unsigned, unsigned, File *);
API int fputs(const char *, File *); API int remove(const char *); API void exit(int);
API void *malloc(unsigned); API void free(void *); API int strcmp(const char *, const char *); API int memcmp(const void *, const void *, unsigned);
API void qsort(void *, unsigned, unsigned, Compare); API double atof(const char *); API int _strcmpi(const char *, const char *);
API int _open(const char *, int, ...); API int _write(int, const void *, unsigned); API int _close(int); API int toupper(int);
API extern File _iob[];
#ifdef CRTDLL
API void __GetMainArgs(int *, char ***, char ***, int);
API extern int _fmode_dll, _osmajor_dll, _winmajor_dll, _osversion_dll, _baseversion_dll, __argc_dll; API extern char *_acmdln_dll, **_environ_dll;
API extern unsigned short *_pctype_dll; API extern double _HUGE_dll;
API char *_strdec(const char *, const char *);
#define _fmode _fmode_dll
#define _acmdln _acmdln_dll
#define _pctype _pctype_dll
#define _environ _environ_dll
#else
API int __getmainargs(int *, char ***, char ***, int, int *);
API extern int _fmode; API extern char *_acmdln, **_environ; API extern unsigned short *_pctype;
#endif
static int checks, failed;
#define CHECK(x) do { checks++; if (!(x)) { failed++; fprintf(_iob + 1, "  %d: %s\n", __LINE__, #x); } } while (0)
static int upward(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
static void last(void) { printf("%s: %d checks, %d failed\n", NAME, checks, failed); }
void mainCRTStartup(void) {
    int count = 0, numbers[] = {5, 3, 9, 1};
    char **list = 0, **environment = 0, text[64];
#ifdef CRTDLL
    __GetMainArgs(&count, &list, &environment, 0);
    CHECK(_osmajor_dll == _winmajor_dll && _winmajor_dll == 10 && (_osversion_dll & 0xFF) == 10 && _baseversion_dll == _osversion_dll);
    CHECK(_HUGE_dll > 1e308 && __argc_dll == 3 && _strdec(text, text + 2) == text + 1);
#else
    int info = 0;
    CHECK(__getmainargs(&count, &list, &environment, 0, &info) == 0);
#endif
    CHECK(count == 3 && list && !strcmp(list[1], "first") && !strcmp(list[2], "and second") && environment && environment[0] && _environ);
    CHECK(_acmdln && _acmdln[0] && _pctype['A'] & 1 && _pctype['7'] & 4 && toupper('q') == 'Q');
    CHECK(_iob[0].file == 0 && _iob[1].file == 1 && _iob[2].file == 2);
    CHECK(sprintf(text, "%05.2f|%s|%d", 3.14159, "text", -7) == 13 && !strcmp(text, "03.14|text|-7") && atof("2.5") == 2.5);
    qsort(numbers, 4, sizeof(int), upward);
    CHECK(numbers[0] == 1 && numbers[1] == 3 && numbers[3] == 9 && !_strcmpi("OLD", "old"));
    void *p = malloc(100000);
    CHECK(p);
    free(p);
    // The mode of files is the DLL's variable, as the program changes it: 0x4000 is text and 0x8000 binary.
    for (int i = 0; i < 2; i++) {
        _fmode = i ? 0x8000 : 0x4000;
        File *f = fopen(NAME ".txt", "w");
        CHECK(f && fputs("a\nb\n", f) >= 0 && !fclose(f));
        f = fopen(NAME ".txt", "rb");
        CHECK(f && fread(text, 1, 64, f) == (i ? 4 : 6) && !memcmp(text, i ? "a\nb\n" : "a\r\nb\r\n", i ? 4 : 6) && !fclose(f));
    }
    CHECK(!remove(NAME ".txt") && !fopen(NAME ".txt", "r"));
    // msvcrt.dll is one runtime for all: what this DLL gives is its own.
    void *m = GetModuleHandleA("msvcrt.dll"), *d = GetModuleHandleA(NAME ".dll");
    CHECK(m && d && m != d && GetProcAddress(d, "malloc") == GetProcAddress(m, "malloc") && GetProcAddress(m, "_iob") == (void *)_iob);
    // mingw's import libraries leave these two out.
    int (*atexit)(void (*)(void)) = GetProcAddress(d, "atexit");
    CHECK(GetProcAddress(d, "_onexit") && atexit && !atexit(last));
    exit(failed ? 1 : 0);
}
