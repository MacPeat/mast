// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// The functions of msvcrt.dll that the Universal runtime left out. In a 32-bit program also what x86 alone has, and the names that
// crtdll.dll, msvcrt20.dll and msvcrt40.dll pass on; a 64-bit one has no such DLL.
#include <windows.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#define CHECK(x) do { checks++; if (!(x)) { failed++; printf("  %d: %s, error %lu, errno %d\n", __LINE__, #x, GetLastError(), errno); } } while (0)
int checks, failed;
static void *from(const char *dll, const char *name) {
    HMODULE m = LoadLibraryA(dll);
    void *p = m ? (void *)GetProcAddress(m, name) : 0;
    checks++;
    if (!p) { failed++; printf("  %s has no %s\n", dll, name); fflush(stdout); ExitProcess(1); }
    return p;
}
#define F(result, name, types) result (*name) types = from("msvcrt.dll", #name)

static void plain(void) {
    F(INT_PTR, _loaddll, (const char *)); F(int, _unloaddll, (INT_PTR)); F(void *, _getdllprocaddr, (INT_PTR, const char *, INT_PTR));
    INT_PTR m = _loaddll("version.dll");
    CHECK(m && _getdllprocaddr(m, "VerQueryValueA", -1) == (void *)GetProcAddress((HMODULE)m, "VerQueryValueA") && !_getdllprocaddr(m, "Nothing", -1));
    CHECK(!_unloaddll(m) && _unloaddll(0x1230000) != 0 && !_loaddll("no such.dll"));
    F(unsigned, _getsystime, (struct tm *)); F(unsigned, _setsystime, (struct tm *, unsigned));
    struct tm t = {0}, *u;
    time_t now = time(0);
    unsigned ms = _getsystime(&t);
    u = localtime(&now);
    CHECK(ms < 1000 && t.tm_year == u->tm_year && t.tm_yday == u->tm_yday && t.tm_wday == u->tm_wday && t.tm_isdst == u->tm_isdst && t.tm_mon == u->tm_mon);
    CHECK(_setsystime(&t, ms) != 0);
    F(void, _seterrormode, (int)); F(void, _beep, (unsigned, unsigned));
    UINT before = SetErrorMode(1);
    _seterrormode(3);
    CHECK(SetErrorMode(before) == 3);
    DWORD ticks = GetTickCount();
    _beep(440, 20);
    CHECK(GetTickCount() - ticks < 2000);
    F(int, _heapset, (unsigned)); F(int, _heapadd, (void *, size_t));
    CHECK(_heapset('Z') == -2);
    errno = 0;
    CHECK(_heapadd(&t, 16) == -1 && errno == ENOSYS);
    F(int, _atoldbl, (void *, const char *));
    long double x = 0;
    CHECK(!_atoldbl(&x, "-1234.5") && x == -1234.5L && !_atoldbl(&x, "0") && x == 0 && !_atoldbl(&x, "4.9406564584124654e-324") && x == (long double)4.9406564584124654e-324);
    CHECK(_atoldbl(&x, "1e999") == 3 && x > 1e308L);
    F(wchar_t *, _wtempnam, (const wchar_t *, const wchar_t *));
    wchar_t *name = _wtempnam(L"C:\\", L"old");
    CHECK(name && wcsstr(name, L"old") && GetFileAttributesW(name) == INVALID_FILE_ATTRIBUTES);
    free(name);
    F(char *, _strdec, (const char *, const char *)); F(char *, _strinc, (const char *)); F(size_t, _strncnt, (const char *, size_t));
    F(unsigned, _strnextc, (const char *)); F(char *, _strninc, (const char *, size_t)); F(char *, _strspnp, (const char *, const char *));
    const char *s = "abc\xE9 def";
    CHECK(_strdec(s, s + 2) == s + 1 && !_strdec(s, s) && _strinc(s) == s + 1 && _strncnt(s, 3) == 3 && _strncnt(s, 100) == 8);
    CHECK(_strnextc(s + 3) == 0xE9 && _strninc(s, 4) == s + 4 && !_strninc(0, 4) && _strspnp(s, "cba") == s + 3 && !_strspnp(s, s));
    F(char *, _mbscpy, (char *, const char *)); F(char *, _mbscat, (char *, const char *)); F(char *, _mbsdup, (const char *));
    char b[16], *c = 0;
    CHECK(_mbscpy(b, "one") == b && _mbscat(b, "two") == b && (c = _mbsdup(b)) && c != b && !strcmp(c, "onetwo"));
    free(c);
    F(int *, __fpecode, (void)); F(int, _matherr, (void *)); F(int, _fpieee_flt, (unsigned long, void *, void *));
    CHECK(__fpecode() && *__fpecode() == 0 && !_matherr(b) && !_fpieee_flt(0xC0000005, 0, 0));
    F(wchar_t *, _getws, (wchar_t *));
    wchar_t line[32];
    CHECK(_getws(line) == line && !wcscmp(line, L"a line") && _getws(line) == line && !wcscmp(line, L"") && !_getws(line));
}

#ifdef _WIN64
static void narrow(void) {
    CHECK(!LoadLibraryA("crtdll.dll") && GetLastError() == 126 && !LoadLibraryA("msvcrt20.dll") && !LoadLibraryA("msvcrt40.dll"));
}
#else
// A function with a __try with __finally in one with __except, as the compiler makes it, with a handler of the runtime's.
extern int guarded(void *handler, int fault);
void *abnormal;
int finals, ended, excepted;
__asm__(
    ".text\n"
    "_guarded:\n push %ebp\n mov %esp, %ebp\n push $-1\n push $scopes\n push 8(%ebp)\n push %fs:0\n mov %esp, %fs:0\n"
    " sub $8, %esp\n push %ebx\n push %esi\n push %edi\n mov %esp, -24(%ebp)\n movl $1, -4(%ebp)\n"
    " cmpl $0, 12(%ebp)\n je 1f\n movl $5, 0\n"
    "1: movl $0, -4(%ebp)\n call final\n movl $-1, -4(%ebp)\n jmp out\n"
    "final:\n call *_abnormal\n mov %eax, _ended\n incl _finals\n ret\n"
    "filter:\n mov $1, %eax\n ret\n"
    "block:\n mov -24(%ebp), %esp\n incl _excepted\n movl $-1, -4(%ebp)\n"
    "out: mov _excepted, %eax\n mov -16(%ebp), %ecx\n mov %ecx, %fs:0\n pop %edi\n pop %esi\n pop %ebx\n mov %ebp, %esp\n pop %ebp\n ret\n"
    ".section .rdata,\"dr\"\n .align 4\nscopes: .long -1, filter, block, 0, 0, final\n .text\n");

static DWORD code;
static LONG CALLBACK privileged(EXCEPTION_POINTERS *p) {
    const BYTE *at = (const BYTE *)p->ContextRecord->Eip;
    if (p->ExceptionRecord->ExceptionCode != 0xC0000096) return 0;
    code = 0xC0000096;
    p->ContextRecord->Eip += at[0] == 0x66 ? 2 : 1;
    return -1;
}
typedef struct { void **table; const char *what; int owns; } Object;
typedef struct { double x, y; } Pair;
#define MEMBER __attribute__((thiscall))

static void classes(const char *dll) {
    void *(MEMBER *new)(Object *) = from(dll, "??0exception@@QAE@XZ"), *(MEMBER *said)(Object *, const char *const *) = from(dll, "??0exception@@QAE@ABQBD@Z");
    void *(MEMBER *copy)(Object *, Object *) = from(dll, "??0exception@@QAE@ABV0@@Z"), (MEMBER *end)(Object *) = from(dll, "??1exception@@UAE@XZ");
    void *(MEMBER *cast)(Object *, const char *const *) = from(dll, "??0bad_cast@@QAE@ABQBD@Z"), *(MEMBER *none)(Object *, const char *) = from(dll, "??0__non_rtti_object@@QAE@PBD@Z");
    void *(*type)(void *) = from(dll, "__RTtypeid"), *(*as)(void *, long, void *, void *, int) = from(dll, "__RTDynamicCast");
    const char *(MEMBER *raw)(void *) = from(dll, "?raw_name@type_info@@QBEPBDXZ"), *(MEMBER *name)(void *) = from(dll, "?name@type_info@@QBEPBDXZ");
    int (MEMBER *before)(void *, void *) = from(dll, "?before@type_info@@QBEHABV1@@Z");
    const char *text = "bad news";
    Object a, b, c, d;
    CHECK(new(&a) == &a && a.table == from(dll, "??_7exception@@6B@") && a.table != from("msvcrt.dll", "??_7exception@std@@6B@"));
    CHECK(said(&b, &text) == &b && !strcmp(((const char *(MEMBER *)(void *))b.table[1])(&b), text) && b.what != text);
    CHECK(copy(&c, &b) == &c && c.what != b.what && !strcmp(c.what, text));
    end(&b); end(&c);
    CHECK(cast(&c, &text) == &c && c.table == from(dll, "??_7bad_cast@@6B@") && none(&d, text) == &d);
    void *ta = type(&a), *tc = type(&c), *td = type(&d);
    CHECK(ta && tc && !strcmp(raw(ta), ".?AVexception@@") && !strcmp(raw(tc), ".?AVbad_cast@@") && !strcmp(name(td), "class __non_rtti_object"));
    CHECK(as(&c, 0, ta, ta, 0) == &c && as(&d, 0, ta, ta, 0) == &d && !as(&c, 0, ta, td, 0) && before(tc, ta) != before(ta, tc) && !before(ta, ta));
    // The deleting destructor ends it; without its bit the memory stays.
    CHECK(((void *(MEMBER *)(void *, int))c.table[0])(&c, 0) == &c && !c.what);
    end(&d);
}

static void narrow(void) {
    const char *dlls[] = {"msvcrt.dll", "crtdll.dll", "msvcrt20.dll", "msvcrt40.dll"};
    F(int, _abnormal_termination, (void));
    abnormal = _abnormal_termination;
    CHECK(!_abnormal_termination());
    for (int i = 0; i < 8; i++) {
        if (i == 3) continue; // crtdll.dll has the older one only
        void *handler = from(dlls[i / 2], i & 1 ? "_except_handler3" : "_except_handler2");
        finals = excepted = 0, ended = 7;
        CHECK(guarded(handler, 0) == 0 && finals == 1 && ended == 0);
        CHECK(guarded(handler, 1) == 1 && finals == 2 && ended == 1);
        CHECK(guarded(handler, 0) == 1 && finals == 3 && ended == 0);
    }
    F(double, _cabs, (Pair)); F(int, _inp, (unsigned short)); F(unsigned short, _inpw, (unsigned short)); F(int, _outp, (unsigned short, int));
    F(unsigned long, _outpd, (unsigned short, unsigned long));
    CHECK(_cabs((Pair){3, 4}) == 5);
    void *handler = AddVectoredExceptionHandler(1, privileged);
    _inp(0x60); CHECK(code == 0xC0000096); code = 0;
    _inpw(0x60); CHECK(code == 0xC0000096); code = 0;
    CHECK((_outp(0x80, 77) & 0xFF) == 77 && code == 0xC0000096); code = 0;
    CHECK(_outpd(0x80, 12345678) == 12345678 && code == 0xC0000096);
    RemoveVectoredExceptionHandler(handler);
    double r, a = 7, b = 2;
    void *p = from("msvcrt20.dll", "_safe_fdiv");
    __asm__("fldl %1\n fldl %2\n call *%3\n fstpl %0" : "=m"(r) : "m"(a), "m"(b), "m"(p) : "st"); CHECK(r == 3.5);
    p = from("msvcrt20.dll", "_safe_fdivr");
    __asm__("fldl %1\n fldl %2\n call *%3\n fstpl %0" : "=m"(r) : "m"(b), "m"(a), "m"(p) : "st"); CHECK(r == 3.5);
    p = from("msvcrt40.dll", "_adj_fprem");
    __asm__("fldl %2\n fldl %1\n call *%3\n fstpl %0\n fstp %%st(0)" : "=m"(r) : "m"(a), "m"(b), "m"(p) : "st", "eax"); CHECK(r == 1);
    p = from("msvcrt40.dll", "_adj_fpatan");
    __asm__("fldl %1\n fldl %1\n call *%2\n fstpl %0" : "=m"(r) : "m"(a), "m"(p) : "st"); CHECK(r > 0.785398 && r < 0.785399);
    classes("msvcrt.dll");
    classes("msvcrt40.dll");
    char text[] = "abc", (*(*chr)(const char *, unsigned)) = from("msvcrt20.dll", "_tcschr"), *(*upper)(char *) = from("msvcrt20.dll", "_tcsupr");
    CHECK(chr(text, 'b') == text + 1 && !strcmp(upper(text), "ABC") && from("msvcrt20.dll", "_tcsdec") == from("msvcrt.dll", "_mbsdec"));
    CHECK(from("crtdll.dll", "_acmdln_dll") == from("msvcrt.dll", "_acmdln") && *(int *)from("crtdll.dll", "_osmode_dll") == 1);
    CHECK(*(void **)from("msvcrt20.dll", "_aexit_rtn") == from("msvcrt.dll", "_exit") && !*(int *)from("msvcrt.dll", "_adjust_fdiv"));
}
#endif
int main(void) {
    plain();
    narrow();
    printf("old: %d checks, %d failed\n", checks, failed);
    return failed != 0;
}
