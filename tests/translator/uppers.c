// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// Random sequences of AVX2 with what may leave a block between: loads and stores, some of memory that isn't there, jumps, SSE,
// vzeroupper and general registers. The translator keeps upper halves in registers until something may need the state, so an
// instruction alone, as in avx.c, says nothing about that. Prints a sum of all registers after each part, and of what an
// exception's handler finds in them: run.sh compares it with the interpreter's. uppers.c [SEQUENCES]
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef CONTEXT_XSTATE
#define CONTEXT_XSTATE (CONTEXT_AMD64 | 0x40)
#endif
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64;

// run(registers: 16 of 32 bytes, code, memory, memory that isn't there)
void run(u8 *registers, void *code, u8 *memory, u8 *nowhere);
#define EACH(X) X(0) X(1) X(2) X(3) X(4) X(5) X(6) X(7) X(8) X(9) X(10) X(11) X(12) X(13) X(14) X(15)
#define PUT_IN(n) " vmovdqu " #n "*32(%rcx), %ymm" #n "\n"
#define PUT_OUT(n) " vmovdqu %ymm" #n ", " #n "*32(%rcx)\n"
#define SAVE(n) " movups %xmm" #n ", (" #n "-6)*16+32(%rsp)\n"
#define LOAD(n) " movups (" #n "-6)*16+32(%rsp), %xmm" #n "\n"
#define OWN(X) X(6) X(7) X(8) X(9) X(10) X(11) X(12) X(13) X(14) X(15)
__asm__(".text\n.globl run\nrun:\n push %rbx\n sub $208, %rsp\n" OWN(SAVE) " mov %rcx, %rbx\n mov %rdx, %rax\n" EACH(PUT_IN)
        " xor %edx, %edx\n call *%rax\n mov %rbx, %rcx\n" EACH(PUT_OUT) " vzeroupper\n" OWN(LOAD) " add $208, %rsp\n pop %rbx\n ret\n");

static u64 seed = 88172645463325252ull, sum = 14695981039346656037ull, caught;
static u32 any(u32 n) { seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; return (u32)(seed >> 20) % n; }
static void add(const void *from, size_t size) { for (size_t i = 0; i < size; i++) sum = (sum ^ ((const u8 *)from)[i]) * 1099511628211ull; }

static LONG CALLBACK handler(EXCEPTION_POINTERS *e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT *c = e->ContextRecord;
    DWORD size = 0;
    M128A *upper = (c->ContextFlags & CONTEXT_XSTATE) == CONTEXT_XSTATE ? LocateXStateFeature(c, 2, &size) : NULL;
    DWORD64 there = 0;
    if (upper && GetXStateFeaturesMask(c, &there) && there & 4) add(upper, 256); else sum += 1;
    add(&c->Xmm0, 256);
    caught++;
    // Every access of memory that isn't there is 5 bytes long.
    c->Rip += 5;
    return EXCEPTION_CONTINUE_EXECUTION;
}

static u8 *to;
static void put(u32 b) { *to++ = (u8)b; }
// A VEX prefix of three bytes, the opcode, and registers alone.
static void vex(u32 map, u32 pp, u32 w, u32 wide, u32 op, u32 reg, u32 v, u32 rm) {
    put(0xC4); put((reg < 8) << 7 | 0x40 | (rm < 8) << 5 | map); put(w << 7 | (~v & 15) << 3 | wide << 2 | pp); put(op);
    put(0xC0 | (reg & 7) << 3 | (rm & 7));
}
// The same with memory: base 0 is r8, which has a byte of displacement, and 1 is r9.
static void vex_memory(u32 pp, u32 wide, u32 op, u32 reg, u32 v, u32 nowhere) {
    put(0xC4); put((reg < 8) << 7 | 0x40 | 1); put((~v & 15) << 3 | wide << 2 | pp); put(op);
    if (nowhere) put((reg & 7) << 3 | 1); else { put(0x40 | (reg & 7) << 3); put(any(4) * 32); }
}
static const u8 three[] = { 0xFE, 0xFC, 0xD4, 0xFA, 0xEF, 0xDB, 0xDF, 0xEB, 0x60, 0x61, 0x62, 0x6C, 0x68, 0x6D, 0xF4, 0x76, 0x64, 0x6B, 0x67, 0xF5, 0xF6, 0xD5, 0xE4, 0xE0 };
static const u8 three_38[] = { 0x00, 0x01, 0x04, 0x40, 0x3B, 0x39, 0x47, 0x45, 0x46, 0x36, 0x28 };
static void one(void) {
    u32 a = any(16), b = any(16), c = any(16), wide = any(8) != 0;
    // Few registers, so that upper halves take each other's place.
    if (any(3)) { a &= 3; b &= 3; c &= 3; }
    switch (any(26)) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: vex(1, 1, 0, wide, three[any(sizeof three)], a, b, c); break;
    case 7: case 8: { u32 op = three_38[any(sizeof three_38)]; vex(2, 1, 0, op == 0x36 ? 1 : wide, op, a, b, c); break; }
    case 9: vex(1, 1, 0, wide, 0x72, 6, a, b); put(any(40)); break;                    // vpslld a, b, n
    case 10: vex(1, 1, 0, wide, 0x73, any(2) ? 3 : 7, a, b); put(any(20)); break;      // vpsrldq, vpslldq
    case 11: vex(1, 1, 0, wide, 0x70, a, 0, b); put(any(256)); break;                  // vpshufd
    case 12: vex(3, 1, 0, 1, 0x46, a, b, c); put(any(256)); break;                     // vperm2i128
    case 13: vex(3, 1, 1, 1, 0x00, a, 0, b); put(any(256)); break;                     // vpermq
    case 14: vex(3, 1, 0, 1, any(2) ? 0x38 : 0x39, a, any(2) ? b : 0, c); if (to[-2] == 0x39) to[-3] |= 0x78; put(any(2)); break; // vinserti128, vextracti128
    case 15: vex(3, 1, 0, wide, 0x4C, a, b, c); put(any(16) << 4); break;              // vpblendvb
    case 16: vex(3, 1, 0, wide, 0x0F, a, b, c); put(any(34)); break;                   // vpalignr
    case 17: vex(2, 1, 0, wide, 0x58, a, 0, b); break;                                  // vpbroadcastd
    case 18: vex(1, 2, 0, wide, any(2) ? 0x6F : 0x7F, a, 0, b); break;                  // vmovdqu
    case 19: vex(1, 0, 0, wide, any(2) ? 0x58 : 0x59, a, b, c); break;                  // vaddps, vmulps
    case 20: vex_memory(2, wide, any(2) ? 0x6F : 0x7F, a, 0, 0); break;
    case 21: vex_memory(1, wide, three[any(8)], a, b, 0); break;
    case 22: if (any(3)) break; vex_memory(2, wide, any(2) ? 0x6F : 0x7F, a, 0, 1); break;
    case 23: if (any(3) == 0) { put(0xC5); put(any(4) ? 0xF8 : 0xFC); put(0x77); } break;                        // vzeroupper, vzeroall
    case 24: put(0x66); put(0x40 | (a > 7) << 2 | (b > 7)); put(0x0F); put(0xFE); put(0xC0 | (a & 7) << 3 | (b & 7)); break;   // paddd
    case 25: put(0xFF); put(0xC2); put(0xF6); put(0xC2); put(1); put(any(2) ? 0x74 : 0x75);                  // inc edx; test dl, 1; jz or jnz over one
        { u8 *way = to; put(0); vex(1, 1, 0, 1, 0xFE, a, b, c); *way = (u8)(to - way - 1); } break;
    }
}

int main(int count, char **given) {
    int many = count > 1 ? atoi(given[1]) : 20000;
    static _Alignas(32) u8 registers[512], memory[256];
    enum { ROOM = 1 << 20 };
    u8 *code = VirtualAlloc(NULL, ROOM, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE), *nowhere = VirtualAlloc(NULL, 4096, MEM_RESERVE, PAGE_NOACCESS);
    if (!code || !nowhere || !(GetEnabledXStateFeatures() & 4)) { printf("no AVX\n"); return 1; }
    AddVectoredExceptionHandler(1, handler);
    to = code;
    for (int i = 0; i < 512; i++) registers[i] = (u8)any(256);
    for (int i = 0; i < 256; i++) memory[i] = (u8)any(256);
    for (int n = 1; n <= many; n++) {
        if (to > code + ROOM - 1024) { to = code; FlushInstructionCache(GetCurrentProcess(), code, ROOM); }
        u8 *start = to;
        for (u32 k = 3 + any(40); k; k--) one();
        put(0xC3);
        for (int i = 0; i < 16; i++) if (any(4) == 0) for (int j = 0; j < 32; j++) registers[32 * i + j] = (u8)any(256);
        // Twice: a block may be made another way once it ran.
        run(registers, start, memory, nowhere); add(registers, 512); add(memory, 256);
        run(registers, start, memory, nowhere); add(registers, 512); add(memory, 256);
        if (n % (many / 10 ? many / 10 : 1) == 0) printf("%d sequences: %016llx, %llu faults\n", n, (unsigned long long)sum, (unsigned long long)caught);
    }
    return 0;
}
