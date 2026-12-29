// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// What the old stream classes do, as text. Microsoft's msvcirt.dll 6.0.8168.0 printed expected.txt, and Mast's has to print the same.
// Large tables are only a count and a sum in it; the argument `full` prints each of their lines.
#include "streams.h"
extern "C" {
__declspec(dllimport) int *__cdecl _errno();
API int printf(const char *, ...); API int sprintf(char *, const char *, ...); 
API int strcmp(const char *, const char *); API unsigned strlen(const char *); API void *memset(void *, int, unsigned); API int memcmp(const void *, const void *, unsigned);
API char *strcpy(char *, const char *);
API void *malloc(unsigned); API void free(void *); API void exit(int); API int remove(const char *); API FILE *fopen(const char *, const char *); API int fclose(FILE *);
API unsigned fread(void *, unsigned, unsigned, FILE *); API unsigned fwrite(const void *, unsigned, unsigned, FILE *); API int _open(const char *, int, ...); API int _close(int);
API int fflush(FILE *); API int setvbuf(FILE *, char *, int, unsigned); API int fputs(const char *, FILE *); API int fgetc(FILE *); API int _read(int, void *, unsigned); API int _write(int, const void *, unsigned); API long _lseek(int, long, int);
API long ftell(FILE *); API int __getmainargs(int *, char ***, char ***, int, int *);
extern API FILE _iob[];
int _fltused = 0;
}
/// The arguments of `printf` here are taken in their order, which a function's needn't be: many of them change the stream.
struct Arg { int kind; long n; double d; const char *s; Arg() : kind(0) {} Arg(int v) : kind(1), n(v) {} Arg(unsigned v) : kind(1), n(v) {} Arg(long v) : kind(1), n(v) {} Arg(unsigned long v) : kind(1), n(v) {} Arg(double v) : kind(2), d(v) {} Arg(const char *v) : kind(3), s(v) {} };
struct Args { Arg a[14]; };
static char *made(char *o, const char *f, const Args &l) {
    int k = 0;
    while (*f) {
        if (*f != '%') { *o++ = *f++; continue; }
        char form[12]; int i = 0;
        do { if (*f != 'l') form[i++] = *f; } while (*f++ != 'l' && !((f[-1] | 32) >= 'a' && (f[-1] | 32) <= 'z'));
        if (f[-1] == 'l') form[i++] = *f++;
        form[i] = 0;
        const Arg &a = l.a[k++]; o += a.kind == 2 ? sprintf(o, form, a.d) : a.kind == 3 ? sprintf(o, form, a.s) : sprintf(o, form, (int)a.n);
    }
    *o = 0; return o;
}
static void say(const char *f, const Args &l) { static char t[4000]; made(t, f, l); fputs(t, _iob + 1); }
#define printf(f, ...) say(f, Args{{__VA_ARGS__}})
#define SHOW(x) printf("  %s = %d\n", #x, (int)(x))
static bool full;
static unsigned sum, lines;
static void noted(const char *f, const Args &l) {
    static char t[4000]; made(t, f, l);
    for (char *p = t; *p; p++) sum = (sum ^ (unsigned char)*p) * 16777619u;
    sum = (sum ^ 10) * 16777619u; lines++;
    if (full) printf("    %s\n", t);
}
#define note(f, ...) noted(f, Args{{__VA_ARGS__}})
static void begin() { sum = 2166136261u; lines = 0; }
static void total(const char *name) { printf("  %s: %u lines, %08x\n", name, lines, sum); }
/// A text with what can't be seen written out.
static const char *seen(const char *s, int n = -1) {
    static char t[4][1024]; static int k; char *o = t[k++ & 3], *p = o;
    if (!s) return "(null)";
    if (n < 0) n = strlen(s);
    for (int i = 0; i < n && p < o + 1000; i++) { unsigned char c = s[i]; if (c >= 32 && c < 127 && c != '\\') *p++ = c; else p += sprintf(p, "\\%02x", c); }
    *p = 0; return o;
}
struct Text : ostrstream { char b[600]; Text() : ostrstream(b, 600) { memset(b, 0, 600); } const char *now() { return seen(b, pcount()); } };

static void constants() {
    printf("constants\n");
    SHOW(ios::basefield); SHOW(ios::adjustfield); SHOW(ios::floatfield); SHOW(filebuf::openprot); SHOW(filebuf::sh_none); SHOW(filebuf::sh_read);
    SHOW(filebuf::sh_write); SHOW(filebuf::binary); SHOW(filebuf::text);
}

static const long bases[] = {0, ios::dec, ios::oct, ios::hex, 48, 112}, adjusts[] = {0, ios::left, ios::right, ios::internal, 6, 14};
template <class N> static void integers(const char *name, const N *v, int n) {
    begin();
    for (int b = 0; b < 6; b++) for (int k = 0; k < 8; k++) for (int j = 0; j < 6; j++) for (int w = 0; w < 14; w += 13) for (int i = 0; i < n; i++) {
        Text s; s.flags(bases[b] | (k & 1 ? ios::showbase : 0) | (k & 2 ? ios::uppercase : 0) | (k & 4 ? ios::showpos : 0) | adjusts[j]); s.width(w); s.fill('*');
        s << v[i]; note("%lx %d %d: %s, %d %d", s.flags(), w, i, s.now(), s.rdstate(), s.width());
    }
    total(name);
}
static void numbers() {
    printf("whole numbers\n");
    static const short sh[] = {0, 1, -1, 255, -300, 32767, -32768}; integers("short", sh, 7);
    static const unsigned short us[] = {0, 1, 255, 32768, 65535}; integers("unsigned short", us, 5);
    static const int in[] = {0, 7, -1, 4096, -123456, 2147483647, (int)0x80000000}; integers("int", in, 7);
    static const unsigned un[] = {0, 9, 65536, 0x80000000, 0xFFFFFFFF}; integers("unsigned", un, 5);
    static const long lo[] = {0, 7, -1, 4096, -123456, 2147483647, (long)0x80000000}; integers("long", lo, 7);
    static const unsigned long ul[] = {0, 9, 65536, 0x80000000, 0xFFFFFFFF}; integers("unsigned long", ul, 5);
    Text s; s << 42 << ' ' << hex << 255 << ' ' << oct << 8 << ' ' << dec << -5 << ' '; s.setf(ios::showbase | ios::hex, ios::showbase | ios::basefield); s << 255u;
    printf("  %s\n", s.now());
}
template <class N> static void reals(const char *name, const N *v, int n) {
    static const int digits[] = {0, 1, 3, 6, 10, 15, 17, 25, -1}; static const long kinds[] = {0, ios::scientific, ios::fixed, ios::scientific | ios::fixed};
    begin();
    for (int f = 0; f < 4; f++) for (int k = 0; k < 8; k++) for (int j = 0; j < 4; j++) for (int d = 0; d < 9; d++) for (int i = 0; i < n; i++) {
        if (j && d % 3) continue;
        // Microsoft's DLL writes these beyond its own buffer, or not at all.
        if (kinds[f] == ios::fixed && (v[i] > 1e14 || digits[d] > 17)) continue;
        Text s; s.flags(kinds[f] | (k & 1 ? ios::showpoint : 0) | (k & 2 ? ios::uppercase : 0) | (k & 4 ? ios::showpos : 0) | adjusts[j]); s.precision(digits[d]);
        if (j) s.width(24); s.fill('#');
        s << v[i]; note("%lx %d %d: %s, %d %d %d", s.flags(), digits[d], i, s.now(), s.rdstate(), s.width(), s.precision());
    }
    total(name);
}
static void floats() {
    printf("real numbers\n");
    static const double zero = 0, d[] = {0, 1, -1.5, 3.14159265358979, 1234567.891, 1e20, -2.5e-7, 1e300, 123456789012345678.0, 0.1, 1e15, 99999.95};
    reals("double", d, 12); reals("long double", (const long double *)d, 12);
    static const float f[] = {0, 1, -1.5f, 3.14159265f, 1234567.891f, 1e20f, -2.5e-7f, 0.1f, 16777217.0f}; reals("float", f, 9);
    Text s; s << 1.0 << ' ' << 0.5f << ' ' << 1e100 << ' ' << 100000.0 << ' ' << 1000000.0 << ' ' << 12345.678; printf("  %s\n", s.now());
}
static void texts() {
    printf("characters and texts\n");
    for (int j = 0; j < 4; j++) for (int w = 0; w < 9; w += 4) {
        Text s; s.flags(adjusts[j]); s.fill('.');
        s.width(w); s << 'c'; s << '|'; s.width(w); s << (unsigned char)'u'; s << '|'; s.width(w); s << (signed char)'s'; s << '|'; s.width(w); s << "text"; s << '|'; s.width(w);
        s << (const unsigned char *)"longer text"; s << '|'; s.width(w); s << (const signed char *)""; s << '|'; s.width(w); s.put('p'); s << '|'; s.width(w); s.write("ab\0c", 4);
        printf("  %d %d: %s w=%d state=%d\n", j, w, s.now(), s.width(), s.rdstate());
    }
    for (int k = 0; k < 6; k++) { Text s; s.flags(k == 1 ? ios::showbase : k == 2 ? ios::uppercase : k == 3 ? ios::left : k == 4 ? ios::internal | ios::showbase : k == 5 ? ios::oct | ios::showbase | ios::uppercase : 0); if (k > 1) s.width(14); s.fill('_');
        s << (const void *)0x12AB << '|' << (const void *)0; printf("  address: %s %lx\n", s.now(), s.flags()); }
    { char from[] = "from another buffer\nand more"; strstreambuf in(from, 0); Text s; s.width(5); s << &in; printf("  streambuf: %s %d w=%d\n", s.now(), s.rdstate(), s.width()); s << &in; printf("  again: %s %d\n", s.now(), s.rdstate()); }
    { Text s; s << "a" << endl << "b" << ends << "c" << flush; s << hex << 255 << dec; printf("  manipulators: %s %lx\n", s.now(), s.flags()); }
    { char b[8]; memset(b, '~', 8); ostrstream s(b, 5); s << "123456789"; printf("  full: %s %d %d", seen(b, 8), s.rdstate(), s.pcount()); s.clear(); s << 'x'; printf(" %d", s.rdstate()); s.clear(); s.put('y'); printf(" %d", s.rdstate()); s.clear(); s.write("z", 1); printf(" %d", s.rdstate()); s.clear(); s << 12; printf(" %d", s.rdstate()); s.clear(); s.width(3); s << "";
      printf(" %d %d\n", s.rdstate(), s.width()); }
    { Text s; s.clear(ios::eofbit); s << "x"; int a = s.rdstate(); s.clear(ios::badbit); s << 5; printf("  after an error: %s %d %d", s.now(), a, s.rdstate()); s.clear(ios::failbit); printf(" opfx %d", s.opfx()); s.clear(); printf(" %d\n", s.opfx()); s.osfx(); }
}

template <class N> static void readings(const char *name, const char *form) {
    static const char *const in[] = {"0", "42 rest", "  -17x", "+9", "0x1F", "0X", "0x", "017", "08", "ff", "FFg", "-", "+", "", "   ", "abc", "32767", "32768", "-32768", "-32769", "65535", "65536", "70000", "2147483647", "2147483648",
        "-2147483648", "-2147483649", "4294967295", "4294967296", "99999999999999999999999999", "-1", "-0x10", "1 2", "12,5", "1.5", "0000000000000000000000000000012", "--3", "\t\n 8", "-65535", "-65536", "1234567890123456", "7fffffff", "ffffffff"};
    static const long how[] = {0, ios::dec, ios::oct, ios::hex, 48}; char line[200], text[64];
    begin();
    for (int b = 0; b < 5; b++) for (int skip = 0; skip < 2; skip++) for (unsigned i = 0; i < sizeof in / sizeof *in; i++) {
        strcpy(text, in[i]); istrstream s(text); s.flags(how[b] | skip); N v = (N)77; *_errno() = 0; s >> v; sprintf(line, form, v); int state = s.rdstate(), count = s.gcount(); s.clear(); char left[64]; s.get(left, 60, '\1');
        note("%lx \"%s\": %s state=%d gcount=%d left=%s", how[b] | skip, seen(in[i]), line, state, count, seen(left));
    }
    total(name);
}
static void extraction() {
    printf("numbers read\n");
    readings<short>("short", "%hd"); readings<unsigned short>("unsigned short", "%hu"); readings<int>("int", "%d"); readings<unsigned>("unsigned", "%u"); readings<long>("long", "%ld"); readings<unsigned long>("unsigned long", "%lu");
    static const char *const in[] = {"0", "1.5", " -2.25e3x", "1e+5", "1E-3", ".5", "5.", ".", "-", "+.5e1", "e5", "1.2.3", "1e400", "-1e400", "1e-400", "3.4e39", "", " ", "abc", "inf", "nan", "1d5", "0x10", "12345678901234567890123456789012345678901234567890", "1,5", "--1", "1e5e5"};
    begin();
    for (int kind = 0; kind < 3; kind++) for (int skip = 0; skip < 2; skip++) for (unsigned i = 0; i < sizeof in / sizeof *in; i++) {
        char text[80], left[80]; strcpy(text, in[i]); istrstream s(text); s.flags(skip); double d = 77; float f = 77; long double l = 77;
        if (kind == 0) s >> d; else if (kind == 1) { s >> f; d = f; } else { s >> l; d = l; }
        int state = s.rdstate(), count = s.gcount(); s.clear(); s.get(left, 70, '\1'); note("%d %d \"%s\": %.9g state=%d gcount=%d left=%s", kind, skip, in[i], d, state, count, seen(left));
    }
    total("real numbers");
    // An exponent that isn't one: Microsoft's puts back one character, but not the one that was there, so only the count is looked at.
    static const char *const cut[] = {"1ex", "1e+x", "e", "E+", "1e-", "1.e", "-.", "+x", ".x", "..5", "1e--5", "1e5+2"};
    for (int i = 0; i < 12; i++) { char text[20]; strcpy(text, cut[i]); istrstream s(text); double d = 77; s >> d; int state = s.rdstate(); s.clear(); printf("  cut: %s %g %d %d\n", cut[i], d, state, s.rdbuf()->in_avail()); }
    static const int wide[] = {0, 1, 2, 4, 20};
    for (int i = 0; i < 5; i++) { char t[] = "  word\tnext \n", a[30]; memset(a, '~', 30); istrstream s(t); s.width(wide[i]); s >> a; printf("  text %d: %s state=%d w=%d gcount=%d", wide[i], seen(a, 8), s.rdstate(), s.width(), s.gcount()); memset(a, '~', 30); s >> (unsigned char *)a; printf(", %s %d", seen(a, 6), s.rdstate()); memset(a, '~', 30); s >> (signed char *)a; printf(", %s %d\n", seen(a, 6), s.rdstate()); }
    { char t[] = " a\n b\xFF", c = '~'; unsigned char u = '~'; signed char g = '~'; istrstream s(t); s >> c >> u; printf("  characters: %02x %02x %d", (unsigned char)c, u, s.rdstate()); s >> g; printf(" %02x %d", (unsigned char)g, s.rdstate()); s >> c; printf(" %02x %d gcount=%d", (unsigned char)c, s.rdstate(), s.gcount()); s >> c; printf(" %d\n", s.rdstate()); }
    { char t[] = " x y"; istrstream s(t); s.unsetf(ios::skipws); char c; s >> c; printf("  without skipping: %02x", c); s >> ws >> c; printf(" %02x", c); s >> hex; printf(" %lx %d\n", s.flags(), s.rdstate()); int n = 5; s >> n; printf("  %d %d\n", n, s.rdstate()); }
    { char t[] = "all of this\nand that"; istrstream s(t); Text o; s >> o.rdbuf(); printf("  into a buffer: %s %d %d", o.now(), s.rdstate(), s.gcount()); s >> o.rdbuf(); printf(" %d\n", s.rdstate()); }
}
static void unformatted() {
    printf("characters read\n");
    const char *const all = "one\ntwo\n\nlast line without an end";
    for (int n = -1; n < 7; n++) {
        char t[60], a[80]; strcpy(t, all);
        { memset(a, '~', 80); istrstream s(t); s.get(a, n); printf("  get %d: %s state=%d gcount=%d peek=%d;", n, seen(a, 7), s.rdstate(), s.gcount(), s.peek()); s.get(a, 5); printf(" %d gcount=%d;", s.rdstate(), s.gcount()); }
        { memset(a, '~', 80); istrstream s(t); s.getline(a, n); printf(" line: %s state=%d gcount=%d peek=%d;", seen(a, 7), s.rdstate(), s.gcount(), s.peek()); }
        if (n >= 0) { memset(a, '~', 80); istrstream s(t); s.read(a, n); printf(" read: %s state=%d gcount=%d;", seen(a, 7), s.rdstate(), s.gcount()); }
        if (n >= 0) { istrstream s(t); s.ignore(n, '\n'); printf(" ignore: state=%d gcount=%d peek=%d", s.rdstate(), s.gcount(), s.peek()); }
        printf("\n");
    }
    { char t[60], a[80]; strcpy(t, all); istrstream s(t); for (int i = 0; i < 6; i++) { memset(a, '~', 80); s.getline(a, 80); printf("  line: %s state=%d gcount=%d\n", seen(a, 4), s.rdstate(), s.gcount()); } }
    { char t[] = "ab", a[10]; istrstream s(t); s.read(a, 5); printf("  read past the end: state=%d gcount=%d get=%d peek=%d\n", s.rdstate(), s.gcount(), s.get(), s.peek()); s.clear(); int c = s.get(); printf("  %d state=%d gcount=%d eof=%d fail=%d bad=%d good=%d not=%d is=%d\n", c, s.rdstate(), s.gcount(), s.eof(), s.fail(), s.bad(), s.good(), !s, (void *)s != 0); }
    { char t[] = "xyz"; istrstream s(t); char c = '~'; unsigned char u = '~'; signed char g = '~'; s.get(c); s.get(u); s.get(g); printf("  %c%c%c %d", c, u, g, s.gcount()); s.get(c); printf(" %02x state=%d gcount=%d\n", (unsigned char)c, s.rdstate(), s.gcount()); s.clear(); s.seekg(3); s.putback('z'); printf("  put back: %d %c", s.rdstate(), s.get()); s.putback('q'); printf(" %d %s", s.rdstate(), t); s.putback('y').putback('x'); printf(" %d", s.rdstate()); s.putback('w'); printf(" %d\n", s.rdstate()); }
    { char t[] = "first;second;third"; istrstream s(t); Text o; s.get(*o.rdbuf(), ';'); printf("  to a buffer: %s state=%d gcount=%d peek=%c", o.now(), s.rdstate(), s.gcount(), s.peek()); char b[4] = "~~~"; strstreambuf small(b, 3, b); s.ignore(); s.get(small, ';'); printf(" | %s state=%d gcount=%d", seen(b, 3), s.rdstate(), s.gcount()); s.clear(); printf(" peek=%c\n", s.peek()); }
    { char t[] = "0123456789"; istrstream s(t); s.seekg(4); printf("  seek: %ld %c", s.tellg(), s.get()); s.seekg(-2, ios::end); printf(" %ld %c", s.tellg(), s.get()); s.seekg(-3, ios::cur); printf(" %ld %c", s.tellg(), s.get()); s.seekg(20); printf(" state=%d %ld", s.rdstate(), s.tellg()); s.clear(); s.seekg(-1); printf(" state=%d %ld sync=%d", s.rdstate(), s.tellg(), s.sync()); s.clear(); s.seekg(0, ios::end); printf(" end=%ld get=%d state=%d tell=%ld", s.tellg(), s.get(), s.rdstate(), s.tellg()); printf(" gcount=%d\n", s.gcount()); }
    { char t[] = "  \t\n  x "; istrstream s(t); s.eatwhite(); printf("  white: %d %c gcount=%d state=%d", s.peek(), s.get(), s.gcount(), s.rdstate()); s.eatwhite(); printf(" %d", s.rdstate()); s.clear(); printf(" ipfx %d", s.ipfx(0)); printf(" %d", s.rdstate()); s.clear(); printf(" ipfx1 %d", s.ipfx(1)); printf(" %d", s.rdstate()); s.isfx(); s.clear(ios::eofbit); printf(" %d %d\n", s.ipfx(0), s.rdstate()); }
}

/// A buffer of the program's, which says what is called.
struct Speaker : streambuf {
    char in[40], space[8]; int at, length; bool quiet;
    Speaker(const char *t = "", int unbuffer = 0) : at(0), quiet(false) { strcpy(in, t); length = strlen(t); if (unbuffer) unbuffered(1); }
    ~Speaker() { if (!quiet) printf(" ~"); }
    int sync() { printf(" sync"); return streambuf::sync(); }
    streambuf *setbuf(char *p, int n) { printf(" setbuf(%d,%d)", p != 0, n); return streambuf::setbuf(p, n); }
    streampos seekoff(streamoff o, ios::seek_dir d, int m) { printf(" seekoff(%ld,%d,%d)", o, d, m); return o == 99 ? -1 : 1000 + o; }
    streampos seekpos(streampos p, int m) { printf(" seekpos(%ld,%d)", p, m); return streambuf::seekpos(p, m); }
    int xsputn(const char *p, int n) { printf(" xsputn(%s,%d)", seen(p, n), n); return streambuf::xsputn(p, n); }
    int xsgetn(char *p, int n) { printf(" xsgetn(%d)", n); return streambuf::xsgetn(p, n); }
    int overflow(int c) { printf(" overflow(%d,%d)", c, out_waiting()); if (c == '!') return -1; if (!pbase()) setp(space, space + 4); else setp(space, space + 4); if (c != -1) { *pptr() = c; pbump(1); } return 0; }
    int underflow() { printf(" underflow"); if (gptr() < egptr()) return (unsigned char)*gptr(); if (at >= length) return -1; int n = length - at > 3 ? 3 : length - at; setg(in, in + at, in + at + n); at += n; return (unsigned char)*gptr(); }
    int pbackfail(int c) { printf(" pbackfail(%d)", c); return c == 'b' ? c : streambuf::pbackfail(c); }
    int doallocate() { printf(" doallocate"); int r = streambuf::doallocate(); printf("=%d,%d", r, blen()); return r; }
    void inside() { printf(" [%d %d %d %d %d %d bare=%d]", blen(), (int)(pptr() - pbase()), (int)(epptr() - pbase()), (int)(gptr() - eback()), (int)(egptr() - eback()), pbase() != 0, unbuffered()); }
    int fill() { return allocate(); } void bare_now(int n) { unbuffered(n); } void hold(char *p, char *e, int d) { setb(p, e, d); } bool holds(char *p) { return base() == p; }
};
static void buffers() {
    printf("a buffer of the program's\n");
    { Speaker b; b.quiet = true; printf("  puts:"); printf(" =%d", b.sputc('a')); printf(" =%d", b.sputc('b')); printf(" =%d", b.sputn("cdefgh", 6)); printf(" =%d", b.sputc('!')); b.inside(); printf("\n  "); printf(" =%d", b.sputn("ij!kl", 5)); printf(" =%d", b.sputc(200)); printf(" =%d", b.sputc(-1)); b.inside(); printf(" sync=%d\n", b.sync()); }
    { Speaker b("abcdefgh"); b.quiet = true; char t[20] = ""; printf("  gets:"); printf(" sgetc=%d", b.sgetc()); printf(" snextc=%d", b.snextc()); printf(" sbumpc=%d", b.sbumpc()); printf(" avail=%d", b.in_avail()); b.stossc(); printf(" avail=%d", b.in_avail()); b.stossc(); printf(" avail=%d", b.in_avail()); printf(" snextc=%d", b.snextc()); printf(" sgetn=%d", b.sgetn(t, 10)); printf(" %s", t); printf(" sbumpc=%d", b.sbumpc()); printf(" snextc=%d", b.snextc()); printf(" sgetc=%d", b.sgetc()); b.inside(); printf("\n"); }
    { Speaker b("abc"); b.quiet = true; printf("  back:"); printf(" =%d", b.sputbackc('b')); printf(" =%d", b.sputbackc('c')); b.sbumpc(); printf(" =%d", b.sputbackc('z')); printf(" sgetc=%d", b.sgetc()); printf(" =%d", b.sputbackc((char)200)); printf(" sync=%d\n", b.sync()); }
    { Speaker b; b.quiet = true; char m[10]; printf("  allocate:"); printf(" =%d", b.fill()); printf(" =%d", b.fill()); b.inside(); printf(" setbuf=%d", b.setbuf(m, 10) != 0); b.hold(0, 0, 0); printf(" setbuf=%d", b.setbuf(m, 10) != 0); printf(" holds=%d", b.holds(m)); printf(" sync=%d", b.sync()); b.hold(0, 0, 0); printf(" setbuf0=%d", b.setbuf(0, 0) != 0); b.inside(); printf(" fill=%d", b.fill()); b.bare_now(0); printf(" setbuf0=%d", b.setbuf(m, 0) != 0); b.inside(); b.hold(m, 0, 0); b.inside(); printf("\n"); }
    { printf("  a stream:"); Speaker b; { ostream s(&b); s << "ab"; printf(" ;"); s << 'c'; printf(" ;"); s << 12; printf(" ;"); s.width(6); s << 34; printf(" ;"); s.width(6); s.setf(ios::left); s << "xy"; printf(" ;"); s.put('p'); printf(" ;"); s.write("rst", 3); printf(" ;"); s << 1.5; printf(" ;"); s.flush(); printf(" state=%d", s.rdstate()); s.clear(); s << endl; printf(" state=%d ;", s.rdstate()); s.clear(); s << "a!b"; printf(" state=%d", s.rdstate()); s.clear(); s.setf(ios::unitbuf); s << 1; printf(" state=%d ;", s.rdstate()); s.clear(); s.unsetf(ios::unitbuf); s.put('!'); printf(" state=%d ;", s.rdstate()); s.clear(); s.width(4); s << "!"; printf(" state=%d end:", s.rdstate()); } printf("\n"); }
    { printf("  an input stream:"); Speaker b("12 word\n x"); { istream s(&b); int n; char t[10], c; s >> n; printf(" %d ;", n); s >> t; printf(" %s ;", t); s >> c; printf(" %c ;", c); printf(" get=%d ;", s.get()); printf(" state=%d", s.rdstate()); s.clear(); s.read(t, 2); printf(" ;"); s.clear(); printf(" tellg=%ld ;", s.tellg()); s.seekg(5); printf(" state=%d ;", s.rdstate()); s.seekg(99, ios::cur); printf(" state=%d ;", s.rdstate()); s.clear(); printf(" sync=%d state=%d ;", s.sync(), s.rdstate()); s.clear(); s.putback('b'); printf(" state=%d ;", s.rdstate()); s.putback('c'); printf(" state=%d ;", s.rdstate()); } printf("\n"); }
    { printf("  tied:"); Speaker b, e, i("5 6"); { ostream o(&b), r(&e); istream s(&i); s.tie(&o); r.tie(&o); o << "w"; printf(" ;"); r << "e"; printf(" ;"); int n; s >> n; printf(" ;"); s.get(); printf(" ;"); s.peek(); printf(" ;"); char t[4]; s.read(t, 3); printf(" state=%d ; %d %d", s.rdstate(), s.tie() == &o, o.tie() == 0); o.clear(); printf(" ;"); s.clear(); s.ipfx(0); printf(" ;"); s.clear(); s.ipfx(1); } printf("\n"); }
    { printf("  positions:"); Speaker b; { ostream s(&b); printf(" %ld", s.tellp()); s.seekp(7); printf(" %d", s.rdstate()); s.seekp(3, ios::end); printf(" %d", s.rdstate()); s.seekp(99); printf(" %d", s.rdstate()); s.clear(ios::failbit); printf(" %ld", s.tellp()); s.seekp(1); printf(" %d", s.rdstate()); } printf("\n"); }
    { printf("  deleted:"); { ostream s(new Speaker); s.delbuf(1); printf(" %d", s.delbuf()); } { ostream s(new Speaker); s.delbuf(1); s << "q"; } printf("\n"); }
    { Speaker b; b.quiet = true; printf("  not a file:"); ostream s(&b); s.osfx(); s.setf(ios::stdio); s.osfx(); printf("\n"); }
}

static void calls() {
    printf("what calls what\n");
#define FROM(text, what) { printf("  " #what ":"); Speaker b(text); b.quiet = true; { istream s(&b); char t[40] = "", c = '~'; int n = 0; double d = 0; Text o; (void)c; (void)n; (void)d; what; printf(" | %s %s %02x %d %g state=%d gcount=%d", seen(t), o.now(), (unsigned char)c, n, d, s.rdstate(), s.gcount()); } printf("\n"); }
    FROM("ab\ncdef", s.get(t, 40)) FROM("ab\ncdef", s.get(t, 2)) FROM("abcdef", s.get(t, 40)) FROM("ab\ncdef", s.getline(t, 40)) FROM("abcdefg", s.getline(t, 7)) FROM("abcdefg", s.getline(t, 8)) FROM("abcdefg", s.getline(t, 9)) FROM("", s.getline(t, 9)) FROM("", s.get(t, 9))
    FROM("ab;cdef", s.get(*o.rdbuf(), ';')) FROM("abcdef", s >> o.rdbuf()) FROM("", s >> o.rdbuf()) FROM("abcdef", s.ignore(4)) FROM("abcdef", s.ignore(4, 'b')) FROM("abc", s.ignore(9)) FROM("abc", s.ignore(9, 'x')) FROM("abcdef", s.read(t, 5)) FROM("abc", s.read(t, 3)) FROM("abc", s.read(t, 0)) FROM("abc", s.get(c)) FROM("", s.get(c)) FROM("", n = s.get()) FROM("\xE9z", n = s.get()) FROM("\xE9z", n = s.peek()) FROM("", n = s.peek())
    FROM(" ab", s.eatwhite()) FROM("  ", s.eatwhite()) FROM("  a", s >> ws) FROM("abcd", s >> c) FROM("", s >> c) FROM(" abcd ef", s >> t) FROM("abc", s >> t) FROM("", s >> t) FROM(" -123 ", s >> n) FROM("123", s >> n) FROM("x12", s >> n) FROM("-x", s >> n) FROM("0x1g", (s >> n)) FROM("0x1g", (s.unsetf(ios::basefield), s >> n)) FROM("1.5e3 x", s >> d) FROM("1e", s >> d) FROM("e", s >> d) FROM("12ab", (s.setf(ios::hex, ios::basefield), s >> n))
    FROM("abc", (s.get(), s.putback('a'))) FROM("abc", s.putback('b')) FROM("abc", s.putback('c')) FROM("abc", n = s.sync()) FROM("abc", n = s.tellg()) FROM("abc", (s.clear(ios::eofbit), s >> t)) FROM("abc", (s.clear(ios::eofbit), s.get(c))) FROM("abc", (s.clear(ios::failbit), n = s.get())) FROM("abc", (s.clear(ios::failbit), s.read(t, 2))) FROM("abc", (s.clear(ios::failbit), s.getline(t, 9))) FROM("abc", (s.clear(ios::failbit), s.ignore(2))) FROM("abc", (s.clear(ios::failbit), n = s.peek())) FROM("abc", (s.clear(ios::failbit), s.putback('q'))) FROM("abc", (s.clear(ios::badbit), s.seekg(1))) FROM("abc", (s.get(), s.clear(ios::failbit), s.get(t, 9)))
    FROM("abc", (n = s.ipfx(0), s.isfx())) FROM("abc", n = s.ipfx(1)) FROM(" abc", n = s.ipfx(9)) FROM("abc", n = b.sgetn(t, 9)) FROM("abc", (n = b.sputbackc('q'))) FROM("abc", (b.sbumpc(), b.sbumpc(), n = b.sputbackc('q'), c = b.sgetc())) FROM("abc", (s >> hex, n = s.flags())) FROM(" \xE9\xA0x", s >> t)
#define TO(what) { printf("  " #what ":"); Speaker b; b.quiet = true; { ostream s(&b); what; printf(" | state=%d", s.rdstate()); } printf("\n"); }
    char many[] = "from memory"; strstreambuf m(many, 0); Speaker talk("talking"), no; talk.quiet = no.quiet = true;
    TO(s << &m) TO(s << &talk) TO(s << &no) TO((s.width(9), s << &no)) TO(s << "abcdefghij") TO((s.width(12), s << "abc")) TO((s.width(8), s << -5)) TO((s.width(8), s.setf(ios::internal), s << -5)) TO((s.width(9), s.setf(ios::internal | ios::hex | ios::showbase), s << 5)) TO(s << endl) TO(s << ends) TO(s << flush) TO(s.put('a')) TO(s << (char)0xE9) TO((s << "abcd", b.sputc(0xE9), b.sputc(-1))) TO(s << "abcd\xE9\xFF") TO(s.write("abcdefghi", 9)) TO(s.write("abc", 0)) TO(s << "") TO((s.width(3), s << "")) TO((s.width(5), s << 'x')) TO((s.setf(ios::unitbuf), s << "ab" << 'c')) TO((s.setf(ios::unitbuf), s.put('x'), s.write("yz", 2))) TO((s.clear(ios::eofbit), s << "x")) TO((s.clear(ios::failbit), s << 1 << 'c' << "t", s.put('p'), s.write("w", 1), s.flush())) TO((s << "abcd", s.put('!'))) TO((s << "abcd", s << '!')) TO((s << "abcd", s << "!")) TO((s << "abcd", s << "xy!zz")) TO((s << "abc", s.width(4), s.fill('!'), s << 7)) TO((s << "abcd", s.write("!", 1))) TO((s << "abcd", s << hex)) TO(s << 1.5f) TO(s << (const void *)0) TO((s.setf(ios::unitbuf | ios::stdio), s.osfx())) TO(b.sputn("abcdefghijk", 11))
}
static void *grows[8]; static int grown;
static void *__cdecl give(long n) { printf(" give(%ld)", n); return grows[grown++ & 7] = malloc(n); }
static void __cdecl take(void *p) { for (int i = 0; i < 8; i++) if (p && grows[i] == p) { printf(" take(%d)", i); grows[i] = 0; } free(p); }
struct Memory : strstreambuf {
    Memory() {} Memory(int n) : strstreambuf(n) {} Memory(void *(__cdecl *a)(long), void (__cdecl *f)(void *)) : strstreambuf(a, f) {} Memory(char *p, int n, char *s = 0) : strstreambuf(p, n, s) {}
    void inside(const char *n) { printf("  %s: size=%d put=%d of %d get=%d of %d bare=%d\n", n, ebuf() ? blen() : 0, (int)(pptr() - pbase()), (int)(epptr() - pbase()), (int)(gptr() - eback()), (int)(egptr() - eback()), unbuffered()); }
};
/// Which locks are held while a buffer's functions run, and after the prefix functions: how often the buffer's, the stream's and the tied stream's.
struct Held : streambuf {
    char c; ios *stream; Held() : c('a'), stream(0) {}
    struct Look : ios { static int depth(ios *i) { return i ? ((Look *)i)->section.depth : 0; } };
    void look(const char *n) { printf(" %s:%d,%d,%d", n, section.depth, Look::depth(stream), stream ? Look::depth(stream->tie()) : 0); }
    int sync() { look("sync"); return 0; } int overflow(int v) { look("overflow"); return 0; } int underflow() { look("underflow"); if (c > 'd') return -1; setg(&c, &c, &c + 1); return c++; }
    int xsputn(const char *p, int n) { look("xsputn"); return n; } int xsgetn(char *p, int n) { look("xsgetn"); return n; } int doallocate() { look("doallocate"); return streambuf::doallocate(); } int fill() { return allocate(); }
    streampos seekoff(streamoff, ios::seek_dir, int) { look("seekoff"); return 1; } int pbackfail(int v) { look("pbackfail"); return v; } streambuf *setbuf(char *, int) { look("setbuf"); return this; }
};
static void locking() {
    printf("locks held\n");
#define HELD(what) { Held b, e; ostream o(&b), other(&e); istream i(&b); (void)i; char t[9]; int n; (void)t; (void)n; printf("  " #what ":"); what; b.stream = &o; b.look(" after"); b.stream = &i; b.look("and"); printf("\n"); }
#define OUT(what) HELD((b.stream = &o, what))
#define IN(what) HELD((b.stream = &i, what))
    OUT(o << 5) OUT(o << "ab") OUT(o << 'c') OUT(o << 1.5) OUT(o << (void *)0) OUT(o << endl) OUT(o << &e) OUT(o.put('a')) OUT(o.write("ab", 2)) OUT(o.flush()) OUT(o.seekp(1)) OUT(o.seekp(1, ios::cur)) OUT(o.tellp()) OUT(o.opfx()) OUT((o.opfx(), o.osfx())) OUT((o.clear(2), o.opfx())) OUT((o.tie(&other), o.opfx())) OUT((o.clear(2), o << 5)) OUT((o.setf(ios::unitbuf), o << 5))
    IN(i >> n) IN(i >> t[0]) IN((i.width(3), i >> t)) IN(i.get()) IN(i.get(t[0])) IN(i.get(t, 3)) IN(i.getline(t, 3)) IN(i.read(t, 3)) IN(i.ignore(2)) IN(i.peek()) IN(i.putback('x')) IN(i.sync()) IN(i.seekg(1)) IN(i.seekg(1, ios::cur)) IN(i.tellg()) IN(i.ipfx(0)) IN(i.ipfx(1)) IN((i.ipfx(1), i.isfx())) IN((i.clear(2), i.ipfx(1))) IN(i.eatwhite()) IN(i >> ws) IN(i >> &e) IN(i.get(e, 'c'))
    HELD((b.sputn("ab", 2), b.sgetn(t, 2), b.sputc('a'), b.sgetc(), b.sbumpc(), b.sbumpc(), b.snextc(), b.sputbackc('x'), b.fill(), b.setbuf(0, 0))) HELD((b.setlock(), b.sputn("ab", 2))) HELD((b.clrlock(), b.lock())) HELD((b.lock(), b.sync(), b.unlock())) HELD((o.lock(), i.lock())) HELD((o.lockbuf(), b.sync(), o.unlockbuf())) HELD((o.clrlock(), o.lock())) HELD((o.setlock(), o.lock(), o.lockbuf()))
    { Held b; printf("  ready:"); { ostream o(&b); o.setlock(); b.stream = &o; b.setlock(); o << 5; o.clrlock(); o << 6; b.clrlock(); o << 7; b.clrlock(); o << 8; } printf("\n"); }
}
struct In : istream { In(streambuf *b) : istream(b) {} int first() { return unread; } int second() { return counted; } istream &any(char *p, int n, int d) { return get(p, n, d); } };
static void finer() {
    printf("finer points\n");
    { char t[] = "ab\ncd", a[9]; In s(new strstreambuf(t, 0)); s.delbuf(1); s.get(a, 9); printf("  members after get: %d %d", s.first(), s.second()); s.getline(a, 9); printf(" getline: %d %d", s.first(), s.second()); memset(a, '~', 9); s.getline(a, 2); printf(" %d %d", s.first(), s.second()); s.any(a, 9, -1); printf(" any: %s %d %d state=%d", a, s.first(), s.second(), s.rdstate()); memset(a, '~', 9); s.get(a, 5); printf(" failed: %s", seen(a, 3)); memset(a, '~', 9); s.read(a, 5); printf(" %s\n", seen(a, 3)); }
    { strstreambuf from; Text o; o << &from; from.sputc('A'); o << &from; printf("  after an empty one: %s", o.now()); from.sputc('B'); from.sputc('C'); o << &from; printf(" %s", o.now()); strstreambuf g; istream s(&g); s >> o.rdbuf(); g.sputc('D'); g.sputc('E'); s.clear(); s.unsetf(ios::skipws); s >> o.rdbuf(); printf(" %s %d", o.now(), s.rdstate()); g.sputc('F'); s >> o.rdbuf(); printf(" %s %d\n", o.now(), s.rdstate()); }
    { char t[] = ""; istrstream s(t); s.unsetf(ios::skipws); char c = 'c', a[4] = "abc"; int n = 5; double d = 5; s >> c; printf("  nothing: %02x %d", (unsigned char)c, s.rdstate()); s.clear(); s >> a; printf(" %s %d", a, s.rdstate()); s.clear(); s >> n; printf(" %d %d", n, s.rdstate()); s.clear(); s >> d; printf(" %g %d", d, s.rdstate()); s.clear(); s.width(1); s >> a; printf(" %s %d %d\n", a, s.rdstate(), s.width()); }
    { Speaker b; b.quiet = true; istream s(&b); b.sputc('a'); printf("  sync fails: %d", s.sync()); printf(" %d", s.rdstate()); ostream o(&b); o.clear(ios::eofbit); o.flush(); printf(" %d", o.rdstate()); o.clear(); o.width(4); o.put('x'); printf(" w=%d", o.width()); o << endl; printf(" w=%d", o.width()); o.clear(); o.write("x", 1); printf(" w=%d", o.width()); o.clear(); o << &b; printf(" w=%d state=%d\n", o.width(), o.rdstate()); }
    { Memory m; m.sputn("0123456789", 10); m.seekoff(3, ios::beg, ios::out); printf("  positions: %ld", m.seekoff(0, ios::end, ios::out)); printf(" %ld", m.seekoff(-2, ios::end, ios::out)); printf(" %ld", m.seekoff(0, ios::cur, ios::out)); m.inside(" 8"); m.sgetc(); printf("  %ld", m.seekoff(0, ios::end, ios::in)); printf(" %ld", m.seekoff(-3, ios::end, ios::in)); printf(" %ld", m.seekoff(9, ios::beg, ios::in)); printf(" %ld", m.seekoff(-1, ios::beg, ios::out)); printf(" %ld", m.seekoff(1, ios::end, ios::in)); printf(" back=%d", m.sputbackc('q')); m.inside(" 9"); m.sputc('X'); m.sputc('Y'); m.sputc('Z'); m.inside("three more"); printf("  %d %d", m.sbumpc(), m.sgetc()); m.inside(" read"); }
    { char t[12] = "abcdefghij"; Memory m(t, 10, t + 4); printf("  fixed: %ld", m.seekoff(0, ios::end, ios::out)); printf(" %ld", m.seekoff(0, ios::beg, ios::out)); printf(" %ld", m.seekoff(6, ios::beg, ios::out)); printf(" %ld", m.seekoff(10, ios::beg, ios::out)); printf(" %ld", m.seekoff(0, ios::end, ios::in)); printf(" %ld", m.seekoff(4, ios::beg, ios::in)); printf(" %ld", m.seekoff(5, ios::beg, ios::in)); m.inside(" now"); printf("  sgetc=%d", m.sgetc()); m.inside(" after"); }
    { Memory m(3); m.sputn("ab", 2); m.sgetc(); m.sputc('c'); m.inside("read then written"); printf("  %d %d %d", m.sbumpc(), m.sbumpc(), m.sbumpc()); printf(" %d", m.sbumpc()); m.inside(" all"); m.freeze(); printf("  frozen: %d", m.sputc('x')); printf(" %d", m.sgetc()); printf(" %d", m.setbuf(0, 9) != 0); m.freeze(0); m.sputc('x'); m.inside(""); m.setbuf(0, 0); for (int i = 0; i < 12; i++) m.sputc('.'); m.inside("setbuf 0"); m.setbuf(0, -4); for (int i = 0; i < 12; i++) m.sputc('.'); m.inside("setbuf -4"); }
    { Memory m; char *p = m.str(); printf("  empty: %d", p == 0); printf(" %d", m.sputc('x')); m.freeze(0); printf(" %d", m.sputc('x')); p = m.str(); m.freeze(0); printf(" %d", p != 0); m.inside(""); }
    { ostrstream s; s << "abc"; s.seekp(1); printf("  pcount %d", s.pcount()); s << 'X' << ends; printf(" %d %s", s.pcount(), s.str()); s.rdbuf()->freeze(0); s.seekp(0, ios::end); printf(" %d %ld\n", s.pcount(), s.tellp()); }
    { Text s; s.width(5); s << hex; printf("  width kept: %d", s.width()); s << endl; printf(" %d", s.width()); s << ends; printf(" %d", s.width()); s << 'c'; printf(" %d %s\n", s.width(), s.now()); }
    { char many[600]; memset(many, 'm', 599); many[599] = 0; strstream s; s << many; char *p = s.str(); printf("  long: %d %d", s.pcount(), p[598]); s.rdbuf()->freeze(0); char back[700]; s >> back; printf(" %d %d\n", strlen(back), s.rdstate()); }
}
struct Open : ios { Open(streambuf *b) : ios(b) {} Open() {} Open(const Open &o) : ios(o) {} void operator=(const Open &o) { ios::operator=(o); } void start(streambuf *b) { init(b); } void look(const char *n) { printf("  %s: bp=%d state=%d del=%d tie=%d flags=%lx prec=%d fill=%02x width=%d\n", n, rdbuf() != 0, rdstate(), delbuf(), tie() != 0, flags(), precision(), (unsigned char)fill(), width()); } };
struct OpenOut : ostream { OpenOut(streambuf *b) : ostream(b) {} OpenOut() {} void operator=(const OpenOut &o) { ostream::operator=(o); } void operator=(streambuf *b) { ostream::operator=(b); } };
static void state() {
    printf("state\n");
    Speaker b; b.quiet = true; Text other;
    { Open a(&b); a.look("made"); a.flags(ios::hex); a.precision(3); a.fill('*'); a.width(9); a.tie(&other); a.clear(ios::badbit | ios::failbit); a.look("changed"); printf("  %d %d %d %d %d %d\n", a.bad(), a.fail(), a.eof(), a.good(), !a, (void *)a != 0);
      Open c(a); c.look("copied"); Open d(&b); d.delbuf(0); d = a; d.look("assigned"); Open e; e.look("bare"); e = a; e.look("bare, assigned"); e.start(&b); e.look("initialised"); e.start(0); e.look("with none"); a.clear(ios::eofbit); printf("  %d %d %d %d\n", a.fail(), a.eof(), a.good(), !a); a.clear(-1); printf("  %d\n", a.rdstate());
      printf("  setf %lx %lx", a.setf(ios::left), a.flags()); printf(" %lx %lx", a.setf(ios::right | ios::dec, ios::adjustfield), a.flags()); printf(" %lx %lx", a.unsetf(ios::hex), a.flags()); printf(" %lx %lx", a.flags(0x12345678), a.flags()); printf(" %d %d %02x %d", a.precision(-4), a.width(-3), (unsigned char)a.fill('\0'), a.precision()); printf(" %d\n", a.tie(0) == &other); }
    { OpenOut a(&b), c(&b); a.width(7); a.fill('x'); a.clear(ios::failbit); a.precision(2); c = a; printf("  ostream = ostream: bp=%d state=%d width=%d fill=%c precision=%d\n", c.rdbuf() == &b, c.rdstate(), c.width(), c.fill(), c.precision()); Speaker n; n.quiet = true; a.tie(&other); a.delbuf(0); a = &n; printf("  ostream = streambuf: bp=%d state=%d width=%d fill=%c precision=%d tie=%d del=%d flags=%lx\n", a.rdbuf() == &n, a.rdstate(), a.width(), a.fill(), a.precision(), a.tie() == &other, a.delbuf(), a.flags()); }
    { ostream_withassign a; printf("  withassign: bp=%d state=%d;", a.rdbuf() != 0, a.rdstate()); a = &b; a.width(3); printf(" bp=%d state=%d;", a.rdbuf() == &b, a.rdstate()); ostream_withassign c(&b); a.setf(ios::hex); a.tie(&other); c = a; printf(" flags=%lx width=%d tie=%d;", c.flags(), c.width(), c.tie() == &other); ostream &o = c; ostream_withassign d; d = o; printf(" bp=%d state=%d\n", d.rdbuf() == &b, d.rdstate()); }
    { char t[] = "77 88"; strstreambuf m(t, 0); istream_withassign a; a = &m; int n = 0; a >> n; printf("  istream_withassign: %d flags=%lx gcount=%d", n, a.flags(), a.gcount()); istream_withassign c; c = a; printf(" flags=%lx state=%d bp=%d", c.flags(), c.rdstate(), c.rdbuf() == &m); c >> n; printf(" %d\n", n); }
    { Open a(&b); long f = ios::bitalloc(), g = ios::bitalloc(); int x = ios::xalloc(), y = ios::xalloc(); printf("  bits %lx %lx, words %d %d", f, g, x, y); a.iword(x) = 5; a.pword(y) = &b; Open c(&b); printf(" %ld %d %d", a.iword(x), a.pword(y) == &b, c.iword(x) == 5); int last = 0; for (int i = 0; i < 40; i++) { int k = ios::xalloc(); if (k < 0) { printf(" ends after %d with %d", last, k); break; } last = k; } int n = 0; long h = 0; for (; n < 40; n++) { long k = ios::bitalloc(); if (k <= 0 && h) { printf(" bits end after %lx with %lx", h, k); break; } h = k; } printf("\n"); }
    { Open a(&b); a.setlock(); a.lock(); a.unlock(); a.lockbuf(); a.unlockbuf(); a.clrlock(); b.setlock(); b.lock(); b.unlock(); b.clrlock(); printf("  locks\n"); }
}

static void memory() {
    printf("memory\n");
    { Memory m; m.inside("empty"); m.sputc('a'); m.inside("one"); for (int i = 0; i < 40; i++) m.sputc('b'); m.inside("41"); m.sputn("0123456789", 10); m.inside("51"); printf("  sgetc=%d", m.sgetc()); m.inside(" read"); char *p = m.str(); m.inside("str"); printf("  frozen put=%d", m.sputc('x')); printf(" %d", p != 0); m.freeze(0); printf(" %d", m.sputc('y')); m.inside(" free"); printf("  seek %ld", m.seekoff(2, ios::beg, ios::out)); printf(" %ld", m.seekoff(1, ios::cur, ios::in)); printf(" %ld", m.seekoff(0, ios::end, ios::out)); printf(" sync=%d\n", m.sync()); printf("  %ld", m.seekoff(200, ios::beg, ios::in)); printf(" %ld", m.seekoff(-1, ios::beg, ios::in)); printf(" %ld", m.seekoff(0, ios::cur, ios::in | ios::out)); printf(" %ld", m.seekoff(4, ios::beg, 3)); printf(" %ld", m.seekpos(6)); printf(" %ld sync=%d", m.seekoff(0, ios::beg, 0), m.sync()); m.inside(" now"); }
    { Memory m(5); m.sputn("abc", 3); m.inside("of 5"); m.sputn("defgh", 5); m.inside("8 in it"); for (int i = 0; i < 20; i++) m.sputc('z'); m.inside("28 in it"); printf("  setbuf %d", m.setbuf(0, 100) == &m); for (int i = 0; i < 20; i++) m.sputc('z'); m.inside(" 48"); }
    { printf("  program's memory:"); { Memory m(give, take); m.sputn("hello", 5); printf(" ;"); for (int i = 0; i < 70; i++) m.sputc('.'); printf(" ;"); m.sgetc(); m.str(); printf(" ;"); m.freeze(0); } printf(" ;"); { Memory m(give, take); m.setbuf(0, 77); m.sputc('a'); m.str(); } printf(" ;"); { Memory m(give, 0); } printf("\n"); }
    { Memory z(0); z.sputc('a'); z.inside("of 0"); Memory y(-7); y.sputc('a'); y.inside("of -7"); }
    { char t[20] = "fixed text"; Memory m(t, 20, t + 5); m.inside("fixed"); m.sputn("ABCDEFGHIJKLMNOPQRST", 20); printf("  %s", seen(t, 20)); m.inside(" full"); printf("  put=%d get=%d str=%d", m.sputc('x'), m.sgetc(), m.str() == t); printf(" setbuf=%d", m.setbuf(0, 5) != 0); m.inside(""); Memory n(t, 6); n.inside("read only"); printf("  put=%d", n.sputc('x')); printf(" back=%d", n.sputbackc('x')); n.sbumpc(); printf(" back=%d %c\n", n.sputbackc('x'), t[0]); printf("  seek %ld %ld %ld\n", n.seekoff(6, ios::beg, 1), n.seekoff(7, ios::beg, 1), n.seekoff(1, ios::beg, 2)); }
    { ostrstream s; printf("  ostrstream: pcount=%d str=%s", s.pcount(), seen(s.str())); s.rdbuf()->freeze(0); }
    { ostrstream s; s << "abc"; printf(" pcount=%d", s.pcount()); s << 4 << ends; char *p = s.str(); printf(" %s", p); s << "more"; printf(" state=%d pcount=%d", s.rdstate(), s.pcount()); s.rdbuf()->freeze(0); s.clear(); s << "z"; printf(" state=%d %s\n", s.rdstate(), seen(s.str(), s.pcount())); s.rdbuf()->freeze(0); }
    { char t[20] = "start"; ostrstream s(t, 20, ios::ate); s << "ed" << ends; printf("  ate: %s %d;", t, s.pcount()); ostrstream a(t, 20, ios::app); a << "!" << ends; printf(" app: %s %d;", t, a.pcount()); ostrstream o(t, 20, ios::out); o << "S"; printf(" out: %s %d;", t, o.pcount()); ostrstream z(t, 0); z << "0123456789abcdef"; printf(" 0: %s %d %d;", t, z.pcount(), z.rdstate()); ostrstream e(t, -1); e << "endless" << ends; printf(" -1: %s %d\n", t, e.pcount()); }
    { strstream s; s << "10 20 thirty"; int a = 0, b = 0; char t[20]; s >> a >> b >> t; printf("  both: %d %d %s state=%d", a, b, t, s.rdstate()); s.clear(); s << " more"; s >> t; printf(" %s %d", t, s.rdstate()); s.clear(); s.seekg(0); s.seekp(1); s << "X"; s >> t; printf(" %s tellg=%ld tellp=%ld pcount=%d\n", t, s.tellg(), s.tellp(), s.pcount()); }
    { char t[20] = "7 8"; strstream s(t, 20, ios::in | ios::out); int a = 0; s >> a; printf("  fixed: %d state=%d", a, s.rdstate()); s << "9 "; s.clear(); s >> a; printf(" %d %d %s pcount=%d;", a, s.rdstate(), t, s.pcount()); strstream e(t, 20, ios::ate); e << 5 << ends; printf(" %s pcount=%d %d\n", t, e.pcount(), e.str() == t); }
    { char t[] = "abcdef"; istrstream s(t, 3); char c[10] = ""; s >> c; printf("  length: %s state=%d str=%d", c, s.rdstate(), s.str() == t); istrstream n(t, 0); n >> c; printf(" %s", c); istrstream u(t, -1); u.get(c, 7); printf(" %s %d\n", c, u.rdstate()); }
}

static void put(const char *name, const char *t, int n) { FILE *f = fopen(name, "wb"); fwrite(t, 1, n, f); fclose(f); }
static const char *held(const char *name) { static char t[300]; FILE *f = fopen(name, "rb"); if (!f) return "(no file)"; int n = fread(t, 1, 299, f); fclose(f); return seen(t, n); }
struct Files : filebuf { Files() {} Files(int f) : filebuf(f) {} Files(int f, char *p, int n) : filebuf(f, p, n) {} void inside(const char *n) { printf("  %s: size=%d put=%d of %d get=%d of %d bare=%d fd=%d\n", n, base() ? blen() : 0, (int)(pptr() - pbase()), (int)(epptr() - pbase()), (int)(gptr() - eback()), (int)(egptr() - eback()), unbuffered(), fd() >= 0); } };
static void files() {
    printf("files\n");
    begin();
    for (int there = 0; there < 2; there++) for (int mode = 0; mode < 256; mode++) {
        remove("m.txt"); if (there) put("m.txt", "old\r\ntext\r\n", 11);
        fstream s("m.txt", mode); int a = s.rdstate(), o = s.is_open(); long p = s.tellp(); s << "N\n"; int b = s.rdstate(); s.close(); int c = s.rdstate();
        note("%d %x: %d %d %ld %d %d %s", there, mode, a, o, p, b, c, held("m.txt"));
    }
    total("modes of fstream");
    begin();
    for (int there = 0; there < 2; there++) for (int mode = 0; mode < 256; mode += 1) {
        remove("m.txt"); if (there) put("m.txt", "old\r\ntext\r\n", 11);
        { ofstream s("m.txt", mode); note("o %d %x: %d %d %s", there, mode, s.rdstate(), s.is_open(), held("m.txt")); }
        remove("m.txt"); if (there) put("m.txt", "old\r\ntext\r\n", 11);
        { ifstream s("m.txt", mode); char t[20] = ""; int a = s.rdstate(); s >> t; note("i %d %x: %d %d %s %d %s", there, mode, a, s.is_open(), t, s.rdstate(), held("m.txt")); }
    }
    total("modes of ofstream and ifstream");
    remove("m.txt"); { ifstream s("m.txt"); printf("  not there: %d %d %s\n", s.rdstate(), s.is_open(), held("m.txt")); } { ifstream s("nowhere\\m.txt"); printf("  no folder: %d %d\n", s.rdstate(), s.is_open()); }
    put("m.txt", "old\r\ntext\r\n", 11);
    { static const int share[] = {filebuf::openprot, filebuf::sh_none, filebuf::sh_read, filebuf::sh_write, filebuf::sh_read | filebuf::sh_write, 0}; printf("  sharing:"); for (int i = 0; i < 6; i++) { fstream a("m.txt", ios::in | ios::out, share[i]); fstream r("m.txt", ios::in | ios::nocreate, filebuf::openprot), w("m.txt", ios::out | ios::app, filebuf::openprot); printf(" %d%d%d", a.is_open(), r.is_open(), w.is_open()); } printf("\n"); }
    { ofstream s("t.txt"); s << "line one\nline two" << endl << 3 << ' ' << 4.5 << '\n'; printf("  tellp=%ld", s.tellp()); s.close(); printf(" %d open=%d fd=%d %s\n", s.rdstate(), s.is_open(), s.fd(), held("t.txt")); s.close(); printf("  closed twice: %d", s.rdstate()); s << "x"; printf(" written: %d\n", s.rdstate()); }
    { ifstream s("t.txt"); char t[40]; int n; double d; s.getline(t, 40); printf("  %s %ld", t, s.tellg()); s >> t; printf(" %s", t); s >> t >> n >> d; printf(" %s %d %g state=%d tellg=%ld", t, n, d, s.rdstate(), s.tellg()); s.get(); printf(" %d", s.get()); printf(" state=%d\n", s.rdstate()); s.clear(); s.seekg(5); printf("  seek: %c %ld", s.get(), s.tellg()); s.seekg(-3, ios::end); printf(" %d %ld", s.get(), s.tellg()); s.seekg(-2, ios::cur); printf(" %d state=%d\n", s.get(), s.rdstate()); }
    { fstream s("t.txt", ios::in | ios::out); char t[40]; s >> t; printf("  both: %s %ld %ld", t, s.tellg(), s.tellp()); s.seekp(0); s << "LINE"; printf(" %ld", s.tellp()); s.seekg(0); s >> t; printf(" %s", t); s.seekp(0, ios::end); s << "end"; s.flush(); printf(" %s", held("t.txt")); s.seekg(-3, ios::end); s >> t; printf(" %s %d\n", t, s.rdstate()); }
    { fstream s("t.txt", ios::in | ios::out | ios::binary); char t[40]; s >> t; s.sync(); printf("  after reading: tellg=%ld", s.tellg()); s << "#"; s.flush(); printf(" %d %s\n", s.rdstate(), held("t.txt")); }
    { Files f; f.inside("closed"); printf("  put=%d", f.sputc('a')); printf(" get=%d sync=%d close=%d seek=%ld", f.sgetc(), f.sync(), f.close() != 0, f.seekoff(0, ios::cur, 1)); printf(" setmode=%d\n", f.setmode(filebuf::binary)); printf("  open=%d", f.open("b.txt", ios::out | ios::in | ios::trunc) == &f); printf(" again=%d", f.open("b.txt", ios::out) != 0); f.inside(""); f.sputc('a'); f.inside("one written"); f.sputn("bcd", 3); printf("  setmode=%x", f.setmode(filebuf::binary)); printf(" %x %x %x %s\n", f.setmode(filebuf::text), f.setmode(filebuf::text), f.setmode(5), held("b.txt")); f.inside("mode set"); for (int i = 0; i < 700; i++) f.sputc('0' + i % 10); f.inside("700 more"); printf("  seek %ld", f.seekoff(0, ios::beg, 1)); f.inside(""); printf("  get=%d", f.sgetc()); f.inside(""); printf("  sync=%d", f.sync()); f.inside(""); f.sbumpc(); f.sbumpc(); printf("  sync=%d", f.sync()); f.inside(""); printf("  %d put=%d", f.sbumpc(), f.sputc('P')); f.inside(""); printf("  close=%d", f.close() == &f); f.inside(""); }
    { printf("  "); FILE *f = fopen("b.txt", "rb"); char t[12]; fread(t, 1, 10, f); printf("%s\n", seen(t, 10)); fclose(f); }
    { int fd = _open("b.txt", 0x8002 | 0x200, 0600); char m[10]; Files f(fd, m, 10); f.inside("ten"); printf("  %d", f.sgetc()); f.inside(""); for (int i = 0; i < 12; i++) f.sbumpc(); f.inside("read on"); printf("  setbuf=%d", f.setbuf(0, 0) != 0); printf(" attach=%d fd=%d close=%d", f.attach(5) != 0, f.fd() == fd, f.close() == &f); printf(" %d\n", _close(fd)); }
    { int fd = _open("b.txt", 0x8002 | 0x200, 0600); { Files f(fd); f.sputc('Q'); } printf("  left open: %d\n", _close(fd)); fd = _open("b.txt", 0x8002, 0600); { ofstream s; s.attach(fd); printf("  attached: %d %d", s.rdstate(), s.fd() == fd); s << "attached"; s.attach(fd); printf(" twice: %d", s.rdstate()); } printf(" close=%d", _close(fd)); fd = _open("b.txt", 0x8002, 0600); { ifstream s(fd, 0, 0); char t[20] = ""; s >> t; printf(" %s at %ld", t[0] == 'a' ? "attached" : t, _lseek(fd, 0, 1)); s.close(); printf(" state=%d", s.rdstate()); } printf(" %d\n", _close(fd)); }
    { ofstream s; char m[30]; printf("  setbuf: %d", s.setbuf(m, 30) != 0); s.open("u.txt"); printf(" %d state=%d", s.setbuf(m, 30) != 0, s.rdstate()); s << "abc"; printf(" %d state=%d %s", s.setbuf(m, 20) != 0, s.rdstate(), held("u.txt")); s.open("u.txt"); printf(" open again: %d\n", s.rdstate()); s.close(); ofstream n; n.setbuf(0, 0); n.open("u.txt"); n << "now"; printf("  unbuffered: %s", held("u.txt")); n << 12; printf(" %s", held("u.txt")); printf(" setmode=%x\n", n.setmode(filebuf::binary)); }
    { ifstream s; s.open("none.txt", ios::nocreate); printf("  open: %d %d;", s.rdstate(), s.is_open()); s.open("t.txt", ios::in); printf(" %d %d;", s.rdstate(), s.is_open()); s.clear(); char c; s >> c; printf(" %c %d;", c, s.fd() > 2); s.close(); s.open("t.txt"); s >> c; printf(" %c %d %d\n", c, s.rdstate(), s.setmode()); }
    { put("e.txt", "one\r\n\x1Atwo", 9); ifstream s("e.txt"); char t[20]; s.read(t, 20); printf("  end mark: %d %s;", s.gcount(), seen(t, s.gcount())); ifstream b("e.txt", ios::binary); b.read(t, 20); printf(" binary: %d %s %d\n", b.gcount(), seen(t, b.gcount()), b.rdstate()); }
    { fstream s("big.bin", ios::in | ios::out | ios::trunc | ios::binary); char t[1500]; for (int i = 0; i < 1500; i++) t[i] = i * 7; s.write(t, 1500); printf("  large: %ld %d", s.tellp(), s.rdstate()); s.write(t, 100); s.write(t, 1500); s.seekg(0); char u[3200]; s.read(u, 3200); printf(" %d state=%d same=%d\n", s.gcount(), s.rdstate(), !memcmp(t, u, 1500) && !memcmp(t, u + 1500, 100) && !memcmp(t, u + 1600, 1500)); }
    const char *const names[] = {"m.txt", "t.txt", "b.txt", "u.txt", "e.txt", "big.bin"}; for (int i = 0; i < 6; i++) remove(names[i]); remove("none.txt");
}
static void standard() {
    printf("standard I/O\n");
    FILE *f = fopen("s.txt", "w+b");
    { stdiostream s(f); printf("  stdiostream: %d %lx file=%d", s.rdstate(), s.flags(), s.rdbuf()->stdiofile() == f); s << "abc" << 12; printf(" ftell=%ld", ftell(f)); fputs("-c-", f); s << 'z' << endl; printf(" tellp=%ld state=%d", s.tellp(), s.rdstate()); s.seekg(0); char t[20]; s >> t; printf(" %s", t); printf(" get=%d get=%d state=%d ftell=%ld\n", s.get(), s.get(), s.rdstate(), ftell(f)); s.clear(); s.seekg(1); s.get(); s.putback('b'); printf("  back: %d %c ftell=%ld", s.rdstate(), s.get(), ftell(f)); printf(" setrwbuf=%d", s.rdbuf()->setrwbuf(16, 16)); s.seekg(0); s >> t; printf(" %s ftell=%ld", t, ftell(f)); s.seekp(0, ios::end); s << "tail"; printf(" ftell=%ld", ftell(f)); s.flush(); printf(" ftell=%ld state=%d\n", ftell(f), s.rdstate()); }
    fclose(f); printf("  %s\n", held("s.txt")); remove("s.txt");
}
static void predefined() {
    printf("cin, cout, cerr and clog\n"); 
    printf("  cout %lx %d tie=%d del=%d fd=%d; cerr %lx tie=%d fd=%d; clog %lx tie=%d fd=%d; cin %lx tie=%d fd=%d\n", cout.flags(), cout.rdstate(), cout.tie() != 0, cout.delbuf(), ((filebuf *)cout.rdbuf())->fd(), cerr.flags(), cerr.tie() == &cout, ((filebuf *)cerr.rdbuf())->fd(), clog.flags(), clog.tie() == &cout, ((filebuf *)clog.rdbuf())->fd(), cin.flags(), cin.tie() == &cout, ((filebuf *)cin.rdbuf())->fd());
    fflush(_iob + 1);
    cout << "  to cout " << 5 << ' ' << hex << 255 << dec << endl; cerr << "  to cerr\n"; clog << "  to clog\n" << flush; cout << "  without an end, "; cerr << "and cerr sends it first\n";
    int a = 0; char w[20] = "", l[40] = ""; cout << "  prompt: "; cin >> a >> w; cin.get(); cin.getline(l, 40); cout << a << ' ' << w << ' ' << l << endl;
    { Iostream_init again; cout << "  another start" << endl; } cout << "  after it" << endl;
    ios::sync_with_stdio(); printf("  synchronized: cout %lx cerr %lx clog %lx cin %lx tie=%d del=%d\n", cout.flags(), cerr.flags(), clog.flags(), cin.flags(), cin.tie() == &cout, cout.delbuf());
    cout << "  one "; printf("two "); cout << "three" << endl; ios::sync_with_stdio(); int c = fgetc(_iob); cin >> w; printf("  %c %s\n", c, w); fflush(_iob + 1);
    while (cin.get() != -1) {} printf("  end: %d\n", cin.rdstate()); fflush(_iob + 1);
    cout << "  the last words, without a flush";
}
static void report() {
    printf("dbp\n"); fflush(_iob + 1);
    struct Fixed : filebuf { void points() { setb((char *)0x1000, (char *)0x1200); setg((char *)0x1000, (char *)0x1010, (char *)0x1020); setp((char *)0x1000, (char *)0x1200); pbump(5); } void none() { setb(0, 0); setg(0, 0, 0); setp(0, 0); } };
    Fixed f; f.points(); f.dbp(); f.none(); fflush(_iob + 1);
}
extern "C" void entry() {
    int n, i = 0; char **a, **e; __getmainargs(&n, &a, &e, 0, &i);
    setvbuf(_iob + 1, 0, 4, 0);
    const char *only = ""; for (i = 1; i < n; i++) if (!strcmp(a[i], "full")) full = true; else only = a[i];
#define PART(f) if (!*only || !strcmp(only, #f)) f()
    PART(constants); PART(numbers); PART(floats); PART(texts); PART(extraction); PART(unformatted); PART(buffers); PART(calls); PART(locking); PART(state); PART(finer); PART(memory); PART(files); PART(standard); 
    if (!strcmp(only, "report")) report();
    PART(predefined);
    exit(0);
}
