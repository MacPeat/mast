// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// The exports that are ARM64 code of their own in an ARM64 program, as guest.s has them for x86-64: those that a stub
// can't be. Each is a leaf, so it needs no unwind data.
//
// A stub is these four words, see `stub_arm` in tools/signatures.py: it loads the runtime's entry from the TEB, gives its
// own address in x17, and jumps; the number is the word after the jump.

.text

// Touches each page of the x15 * 16 bytes below the stack pointer, from the top. Compilers count on it changing nothing but
// x16, x17 and the flags.
.globl __chkstk
.p2align 4
__chkstk:
    subs x17, sp, x15, lsl #4
    csel x17, xzr, x17, lo
    mov x16, sp
    and x16, x16, #~0xFFF
    and x17, x17, #~0xFFF
1:  cmp x16, x17
    b.ls 2f
    sub x16, x16, #1, lsl #12
    ldr xzr, [x16]
    b 1b
2:  ret

.globl DbgBreakPoint
.p2align 4
DbgBreakPoint:
    brk #0xF000
    ret

.globl DbgUserBreakPoint
.p2align 4
DbgUserBreakPoint:
    brk #0xF000
    ret

// Where a function of the guest's returns to that Mast called: a stub of number 0, which ends the run with x0 as the result.
// The unwinder knows both by their addresses, see `arm::step`.
.globl MastCallbackReturn
.p2align 4
MastCallbackReturn:
    ldr x16, [x18, #0x1F00]
    adr x17, MastCallbackReturn
    br x16
    .word 0x80000000

.globl MastConsolidateReturn
.p2align 4
MastConsolidateReturn:
    ldr x16, [x18, #0x1F00]
    adr x17, MastConsolidateReturn
    br x16
    .word 0x80000000

// msvcrt.dll's type_info::~type_info(this).
.globl "??1type_info@@UEAA@XZ"
.p2align 4
"??1type_info@@UEAA@XZ":
    ret

// The methods of an interface that a proxy leaves to the interpreter, as guest.s has them for x86-64: the number is in x8.
.macro PROXY_METHOD number
    movz w8, #\number
    ldr x16, [x0, #8]
    br x16
    nop
.endm
.macro PROXY_BASE number
    ldr x0, [x0, #16]
    ldr x16, [x0]
    ldr x16, [x16, #8 * \number]
    br x16
.endm
.p2align 4
.globl MastProxy_Methods
MastProxy_Methods:
.set N, 3
.rept 500
    PROXY_METHOD N
    .set N, N + 1
.endr
.p2align 4
.globl MastProxy_Bases
MastProxy_Bases:
.set N, 3
.rept 500
    PROXY_BASE N
    .set N, N + 1
.endr
.macro PROXY_EXPORTS number
    .p2align 4
    .globl ObjectStublessClient\number
ObjectStublessClient\number:
    PROXY_METHOD \number
    .p2align 4
    .globl NdrProxyForwardingFunction\number
NdrProxyForwardingFunction\number:
    PROXY_BASE \number
.endm
.irp number, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32
    PROXY_EXPORTS \number
.endr
