// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// older.exe [FOLDER]   what D3DCompiler_33.dll to D3DCompiler_43.dll have and say: their ordinals, and what they answer to the
// same few shaders, with sizes as if a pointer had 4 bytes. older.txt has what Microsoft's own say; FOLDER is where such are, to compare with.
#include <initializer_list>
#include <windows.h>
#include <setjmp.h>
#include <stdio.h>
#include <string>
typedef std::string S;
static HMODULE m;
template <class F> static F fn(const char *n) { return (F)(void *)GetProcAddress(m, n); }
typedef HRESULT(WINAPI *Compile)(LPCVOID, SIZE_T, LPCSTR, const void *, void *, LPCSTR, LPCSTR, UINT, UINT, void **, void **);
// A method by its number: these interfaces aren't in any header of today.
struct Method { void *f; template <class... A> UINT_PTR operator()(A... a) { return ((UINT_PTR(WINAPI *)(A...))f)(a...); } };
static Method at(void *o, int i) { return {(*(void ***)o)[i]}; }
static S bytes(void *blob) { return blob ? S((char *)at(blob, 3)(blob), (size_t)at(blob, 4)(blob)) : S(); }
static const GUID IDS[] = {
    {0xd40e20b6, 0xf8f7, 0x42ad, {0xab, 0x20, 0x4b, 0xaf, 0x8f, 0x15, 0xdf, 0xaa}}, {0xc3457783, 0xa846, 0x47ce, {0x95, 0x20, 0xce, 0xa6, 0xf6, 0x6e, 0x74, 0x47}},
    {0x17f27486, 0xa342, 0x4d10, {0x88, 0x42, 0xab, 0x08, 0x74, 0xe7, 0xf6, 0x70}}, {0x0a233719, 0x3960, 0x4578, {0x9d, 0x7c, 0x20, 0x3b, 0x8b, 0x1d, 0x9c, 0xc1}},
    {0x8d536ca1, 0x0cca, 0x4956, {0xa8, 0x37, 0x78, 0x69, 0x63, 0x75, 0x55, 0x84}}, {0, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}}};
static const char *const NAMES[] = {"10", "10.1", "11 of 42", "11 of 43", "11 of 47", "IUnknown"};
static unsigned char room[256];
// What a method wrote: names and numbers. Bytes that it left alone are the `9D` they were; the size is how far it wrote.
static void *clean() { memset(room, 0x9D, sizeof room); return room; }
static UINT u(size_t i) { return *(UINT *)(room + i); }
static size_t size() { size_t n = sizeof room; while (n && room[n - 1] == 0x9D) n--; return n; }
static const char *text(size_t i) { const char *p = *(const char **)(room + i); return p ? p : "none"; }
static const size_t W = sizeof(void *);
static void numbers(size_t from, int n) { for (int i = 0; i < n; i++) printf(" %x", u(from + 4 * i)); }
static const char SOURCE[] =
    "cbuffer A : register(b1) { float4 c = float4(1, 2, 3, 4); float3x2 m; struct { float a; int2 b; } s[2]; };\n"
    "Texture2D t : register(t2); SamplerState k : register(s1);\n"
    "float4 vs(float4 p : POSITION, uint i : SV_VertexID, out float2 u : TEXCOORD1) : SV_Position { u = p.xy * m._11 + s[1].a; return p * c + i; }\n"
    "float4 ps(float4 p : SV_Position, float2 u : TEXCOORD1) : SV_Target { return t.Sample(k, u) * c; }\n"
    "#ifdef C\nRWBuffer<float> o; [numthreads(2, 3, 4)] void cs(uint3 i : SV_DispatchThreadID) { o[i.x] = c.x; }\n#endif\n";
static void type(void *y, int version) {
    clean(); HRESULT r = (HRESULT)at(y, 0)(y, room);
    printf("      type %08lx", r); if (r) { puts(""); return; }
    // Version 40 still counts what is no array as one element, and Mast's as none, as the later ones.
    if (version == 40 && u(16) == 1) memset(room + 16, 0, 4);
    numbers(0, 7); printf(", %u bytes\n", (UINT)(size() > 28 ? 1 : 0));
}
static void reflected(void *o, bool ten, bool more, char stage, int version) {
    clean(); at(o, 3)(o, room);
    // Not the compiler's name, nor how many instructions of each kind it made of the source.
    printf("    shader %x", u(0)); numbers(2 * W + 4, 4); printf(", %u bytes\n", (UINT)(size() - 2 * (W - 4)));
    for (UINT_PTR i = 0; i < 4; i++) { clean(); HRESULT r = (HRESULT)at(o, 6)(o, i, room); printf("    resource %08lx", r); if (!r) { printf(" %s", text(0)); numbers(W, 7); } puts(""); }
    for (int w = 7; w < 9; w++) for (UINT_PTR i = 0; i < 3; i++) {
        clean(); HRESULT r = (HRESULT)at(o, w)(o, i, room);
        printf("    %s %08lx", w == 7 ? "in" : "out", r); if (r) { puts(""); continue; }
        // Versions 33 and 34 give a target no kind, and Mast's the 64 of the later ones.
        if (version < 35 && w == 8 && stage == 'p') *(UINT *)(room + W + 8) = 0x40;
        printf(" %s", text(0)); numbers(W, 4); printf(" %x %x", room[W + 16], room[W + 17]);
        // Direct3D 10's ends here, and what else its structure has room for isn't said.
        if (!ten) printf(" %x, %u bytes", u(W + 20), (UINT)(size() - (W - 4)));
        puts("");
    }
    void *b = (void *)at(o, 4)(o, (UINT_PTR)0);
    // Not said: the first one has a value, which Microsoft's tell from version 43 on, and Mast's always.
    clean(); HRESULT r = (HRESULT)at(b, 0)(b, room); printf("    buffer %08lx %s", r, text(0)); numbers(W, 4); puts("");
    for (UINT_PTR i = 0; i < 4; i++) {
        void *v = (void *)at(b, 1)(b, i);
        clean(); r = (HRESULT)at(v, 0)(v, room); printf("     variable %08lx", r); if (r) { puts(""); continue; }
        printf(" %s %x %x", text(0), u(W), u(W + 4)); printf(", %s, %u bytes\n", *(void **)(room + (W == 8 ? 24 : 16)) && i != 0 ? "a value" : "no value", (UINT)(size() > (W == 8 ? 32 : 20)));
        void *y = (void *)at(v, 1)(v); type(y, version);
        if (i == 2) for (UINT_PTR j = 0; j < 3; j++) { printf("      %s\n", (char *)at(y, 3)(y, j) ? (char *)at(y, 3)(y, j) : "none"); type((void *)at(y, 1)(y, j), version); }
    }
    if (!ten || more) { void *v = (void *)at(o, ten ? 9 : 10)(o, "m"); clean(); r = (HRESULT)at(v, 0)(v, room); printf("    by name %08lx %s\n", r, r ? "" : text(0)); }
    if (!ten || more) for (const char *n : {"t", "zz"}) { clean(); r = (HRESULT)at(o, ten ? 10 : 11)(o, n, room); printf("    by name %08lx %s\n", r, r ? "" : text(0)); }
    // Versions 33 to 36 have one method fewer.
    if (ten && more && version >= 37) { UINT a = 9, b = 9, c = 9; HRESULT x = (HRESULT)at(o, 15)(o, &a), y = (HRESULT)at(o, 16)(o, &b), z = (HRESULT)at(o, 17)(o, &c); printf("    primitive %08lx %x, level 9 %08lx %x, samples %08lx %x, nowhere %08lx\n", x, a, y, b, z, c, (HRESULT)at(o, 11)(o, (void *)0)); }
    if (!ten) { UINT a = 9; printf("    primitive %x, samples %x, slots %x,", (UINT)at(o, 16)(o), (UINT)at(o, 17)(o), (UINT)at(o, 18)(o)); printf(" level %08lx\n", (HRESULT)at(o, 19)(o, &a)); }
    if (!ten && more && stage == 'c') { UINT x = 9, y = 9, z = 9, n = (UINT)at(o, 20)(o, &x, &y, &z); printf("    group %u %u %u %u\n", n, x, y, z); }
}
int main(int c, char **v) {
    setvbuf(stdout, 0, _IONBF, 0);
    for (int version = 33; version <= 43; version++) {
        char name[300];
        snprintf(name, sizeof name, "%s%sD3DCompiler_%d.dll", c > 1 ? v[1] : "", c > 1 ? "\\" : "", version);
        m = LoadLibraryA(name);
        if (!m) { printf("%d: no DLL, %lu\n", version, GetLastError()); return 1; }
        // Its functions by their numbers.
        char *base = (char *)m;
        auto h = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
        auto e = (IMAGE_EXPORT_DIRECTORY *)(base + h->OptionalHeader.DataDirectory[0].VirtualAddress);
        printf("%d:", version);
        for (UINT i = 0; i < e->NumberOfFunctions; i++) for (UINT j = 0; j < e->NumberOfNames; j++)
            if (((WORD *)(base + e->AddressOfNameOrdinals))[j] == i) {
                // Two have each other's numbers in 32 bits from version 40 on. Here they are said as in 64.
                S n = base + ((DWORD *)(base + e->AddressOfNames))[j];
                if (W == 4 && version >= 40) { if (n == "D3DDisassemble") n = "D3DDisassemble10Effect"; else if (n == "D3DDisassemble10Effect") n = "D3DDisassemble"; }
                printf(" %u %s", e->Base + i, n.c_str());
            }
        puts("");
        bool ten = version < 40;
        Compile compile = fn<Compile>(ten ? "D3DCompileFromMemory" : "D3DCompile");
        void *reflect = fn<void *>(ten ? "D3DReflectCode" : "D3DReflect");
        for (const char *target : {"vs_4_0", "ps_4_0", "ps_4_1", "ps_5_0", "cs_5_0"}) {
            char entry[3] = {target[0], target[1], 0};
            const char *macros[4] = {target[0] == 'c' ? "C" : 0, "1", 0, 0};
            void *code = 0, *errors = 0;
            HRESULT r = compile(SOURCE, sizeof SOURCE - 1, "x.hlsl", macros, 0, entry, target, 0, 0, &code, &errors);
            printf("  %s %08lx", target, r);
            if (!code) { S t = bytes(errors); printf(" %s\n", t.substr(0, t.find('\n')).c_str()); continue; }
            S s = bytes(code);
            // Its parts, whose sizes are the compiler's own matter.
            const UINT *w = (const UINT *)s.data();
            for (UINT i = 0; i < w[7]; i++) printf(" %.4s", s.data() + w[8 + i]);
            puts("");
            for (int i = 0; i < 6; i++) {
                void *o = 0;
                r = ten ? ((HRESULT(WINAPI *)(const GUID *, const void *, SIZE_T, void **))reflect)(IDS + i, s.data(), s.size(), &o)
                        : ((HRESULT(WINAPI *)(const void *, SIZE_T, const GUID *, void **))reflect)(s.data(), s.size(), IDS + i, &o);
                printf("   %s: %08lx\n", NAMES[i], r);
                if (r || !o) continue;
                printf("    asked:"); for (int j = 0; j < 6; j++) { void *q = 0; HRESULT a = (HRESULT)at(o, 0)(o, IDS + j, &q); printf(" %08lx", a); if (q) at(q, 2)(q); } puts("");
                if (i == 5) { at(o, 2)(o); continue; }
                reflected(o, ten, ten ? i == 1 : version == 43, target[0], version);
                printf("    let go %u\n", (UINT)at(o, 2)(o));
            }
            // What the other functions make of it.
            typedef HRESULT(WINAPI *Part)(LPCVOID, SIZE_T, void **);
            for (const char *n : {"D3DGetInputSignatureBlob", "D3DGetOutputSignatureBlob", "D3DGetInputAndOutputSignatureBlob"}) {
                void *b = 0; r = fn<Part>(n)(s.data(), s.size(), &b); S p = bytes(b); printf("   %s %08lx %u\n", n, r, (UINT)p.size());
            }
            void *b = 0; r = fn<Part>(ten ? "D3DGetCodeDebugInfo" : "D3DGetDebugInfo")(s.data(), s.size(), &b); // Without any there, versions 33 to 42 give an empty blob.
            if (!r && !bytes(b).size()) r = E_FAIL; printf("   debug %08lx\n", r);
            b = 0; r = fn<HRESULT(WINAPI *)(LPCVOID, SIZE_T, UINT, LPCSTR, void **)>(ten ? "D3DDisassembleCode" : "D3DDisassemble")(s.data(), s.size(), 0, 0, &b);
            S t = bytes(b); size_t k = t.find(entry[0] == 'c' ? "cs_" : target[0] == 'v' ? "vs_" : "ps_"); printf("   text %08lx %s\n", r, k == S::npos ? "" : t.substr(k, 6).c_str());
        }
        for (const char *target : {"vs_1_1", "vs_2_0", "vs_3_0", "ps_2_0", "ps_2_a", "ps_3_0"}) {
            const char *s = target[0] == 'v' ? "float4 f(float4 p : POSITION) : POSITION { return p * 2; }" : "sampler t; float4 f(float2 p : TEXCOORD0) : COLOR { return tex2D(t, p); }";
            void *code = 0; HRESULT r = compile(s, strlen(s), 0, 0, 0, "f", target, 0, 0, &code, 0); printf("  %s %08lx %08x\n", target, r, code ? *(UINT *)at(code, 3)(code) : 0);
        }
        const char *s = "#define A(x) x + x\nfloat f = A(B);\n", *macros[4] = {"B", "3", 0, 0};
        void *b = 0; HRESULT r = fn<HRESULT(WINAPI *)(LPCVOID, SIZE_T, LPCSTR, const void *, void *, void **, void **)>(ten ? "D3DPreprocessFromMemory" : "D3DPreprocess")(s, strlen(s), "p.hlsl", macros, 0, &b, 0);
        S t = bytes(b); printf("  preprocessed %08lx %s\n", r, t.find("3 + 3") != S::npos ? "3 + 3" : "");
        // By number, as a program may import them.
        printf("  by number %d\n", GetProcAddress(m, (LPCSTR)(UINT_PTR)(ten ? 1 : version == 40 ? 2 : 3)) == (FARPROC)compile);
    }
    puts("older: done");
}
