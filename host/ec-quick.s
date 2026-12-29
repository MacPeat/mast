// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// The functions of ec-quick.h for threads, the time, locks and events: what each does is in signatures/guest.s, in the same order,
// and in runtime/src/sync.rt and cell.rt.
//
// The same words are read and written by x86-64 code at the same time, whose translation keeps x86's order: every atomic instruction is
// one with acquire and release, or has a `dmb`, and all others are ordered but for a store and a later load. Here:
// - Who takes something, a lock or a signal, does so by casal. Its acquire keeps everything after it behind it, and it reads what the release
//   of the one before wrote, by either kind of code, so all that was done under the lock is seen.
// - Who lets go does so by casal too. Its release keeps everything before it in front of it. As x86's, the pair also keeps
//   a load after it behind a store before it, by Arm's "barrier-ordered-before", which some programs count on; casa and casl take as long.
// - A casal that finds something else stores nothing and orders less. Then the function tries again, goes the slow way or says that it
//   didn't get the lock, which promises nothing.
// - Who only looks, and is content, loads with acquire: what was written before that word is seen.

#include "host/state.h"
#include "host/ec.h"
#include "host/ec-quick.h"

#define TEB_THREAD_ID 0x48
#define TEB_PROCESS_ID 0x40
#define TEB_PEB 0x60
#define TEB_LAST_ERROR 0x68
#define TEB_SLOTS 0x1480
#define TEB_MORE_SLOTS 0x1780
// What Mast has in the PEB, see process::OWN_IN_PEB.
#define PEB_HEAP 0x30
#define PEB_CLOCK 0xF00
#define PEB_CELLS 0xF08
#define PEB_CELL_LIMIT 0xF10
#define PEB_WAITERS 0x4000
// The last rdtsc of the thread's, and how much more each is, see `stamp` in cpu/src/integer.rt.
#define THREAD_STAMP 0x218
#define STAMP_STEP 16

.section __TEXT,__mast_ecq,regular,pure_instructions
.p2align 5
// The slow way: the export, by the thunk that the caller brought, or by Mast's, as in mast_ec_check. A thread that is to stop does so before
// its first instruction, where all is the program's: see `to_thunk` in ec.c.
.globl _mast_ec_slow
_mast_ec_slow:
    adr x16, _mast_ec_finish
    cmp x30, x16
    b.eq 2f
    lsr x17, x10, #47
    cbnz x17, 1f
    adrp x16, _mast_ec_map@PAGE
    ldr x16, [x16, _mast_ec_map@PAGEOFF]
    lsr x17, x10, #15
    ldrb w17, [x16, x17]
    ubfx x16, x10, #12, #3
    lsr w17, w17, w16
    tbz w17, #0, 1f
    mov x11, x10
    br x11
1:  adrp x11, _mast_ec_thunk@PAGE
    ldr x11, [x11, _mast_ec_thunk@PAGEOFF]
    br x11
2:  udf #0x4D47
.globl _mast_ec_slow_ends
_mast_ec_slow_ends:
// Where a function returns to if the thread is to stop, see mast_ec_signal.
.globl _mast_ec_finish
_mast_ec_finish:
    udf #0x4D46

ECQ GetCurrentThreadId
    ldr w0, [x18, #TEB_THREAD_ID]
    ret
ECQ GetCurrentProcessId
    ldr w0, [x18, #TEB_PROCESS_ID]
    ret
ECQ GetCurrentProcess
    mov x0, #-1
    ret
ECQ GetCurrentThread
    mov x0, #-2
    ret
ECQ GetProcessHeap
    ldr x0, [x18, #TEB_PEB]
    ldr x0, [x0, #PEB_HEAP]
    ret
ECQ RtlGetCurrentPeb
    ldr x0, [x18, #TEB_PEB]
    ret
.irp name, GetLastError, RtlGetLastWin32Error
ECQ \name
    ldr w0, [x18, #TEB_LAST_ERROR]
    ret
.endr
.irp name, SetLastError, RtlSetLastWin32Error
ECQ \name
    str w0, [x18, #TEB_LAST_ERROR]
    ret
.endr

// x16 = 0x1480 below the place of slot w0. To 9 if the thread has none.
.macro SLOT
    cmp w0, #64
    b.hs 1f
    add x16, x18, w0, uxtw #3
    b 2f
1:  cmp w0, #1088
    b.hs 9f
    ldr x16, [x18, #TEB_MORE_SLOTS]
    cbz x16, 9f
    add x16, x16, w0, uxtw #3
    sub x16, x16, #0x1000
    sub x16, x16, #(TEB_SLOTS + 512 - 0x1000)
2:
.endm
ECQ TlsGetValue
    SLOT
    str wzr, [x18, #TEB_LAST_ERROR]
    ldr x0, [x16, #TEB_SLOTS]
    ret
9:  b _mast_ec_slow
ECQ TlsGetValue2
    SLOT
    ldr x0, [x16, #TEB_SLOTS]
    ret
9:  b _mast_ec_slow
ECQ TlsSetValue
    SLOT
    str x1, [x16, #TEB_SLOTS]
    mov w0, #1
    ret
9:  b _mast_ec_slow

// x16 = units of 100 ns, from the same counter as rdtsc's, and never less than the thread's last rdtsc gave. To 9: where that isn't
// the clock.
.macro CLOCK
    ldr x17, [x18, #TEB_PEB]
    ldr x17, [x17, #PEB_CLOCK]
    cbz x17, 9f
    adrp x15, _mast_ec_ahead@PAGE
    ldr w15, [x15, _mast_ec_ahead@PAGEOFF]
    ldr x12, [x18, #EC_TEB_THREAD]
    ldr x11, [x12, #THREAD_STAMP]
    isb
    mrs x16, cntvct_el0
    lsl x16, x16, x15
    add x11, x11, #STAMP_STEP
    subs x15, x16, x11
    csel x16, x11, x16, mi
    str x16, [x12, #THREAD_STAMP]
    umulh x16, x16, x17
.endm
ECQ QueryPerformanceCounter
    CLOCK
    str x16, [x0]
    mov w0, #1
    ret
9:  b _mast_ec_slow
ECQ QueryInterruptTimePrecise
    CLOCK
    str x16, [x0]
    ret
9:  b _mast_ec_slow
ECQ QueryPerformanceFrequency
    mov w16, #(10000000 & 0xFFFF)
    movk w16, #(10000000 >> 16), lsl #16
    str x16, [x0]
    mov w0, #1
    ret
.irp name, GetTickCount, GetTickCount64
ECQ \name
    CLOCK
    mov w17, #10000
    udiv x0, x16, x17
    .ifc \name, GetTickCount
    mov w0, w0
    .endif
    ret
9:  b _mast_ec_slow
.endr

// A lock's word, for a turn of a loop that waits.
.macro PAUSE
    yield
.endm
ECQ RtlAcquireSRWLockExclusive
    mov w12, #200
    mov w17, #1
1:  mov x16, #0
    casal x16, x17, [x0]
    cbnz x16, 2f
    ret
2:  PAUSE
    subs w12, w12, #1
    b.eq 9f
    ldr x16, [x0]
    cbz x16, 1b
    b 2b
9:  b _mast_ec_slow
ECQ RtlReleaseSRWLockExclusive
    mov w16, #1
    casal x16, xzr, [x0]
    cmp x16, #1
    b.ne 9f
    ret
9:  b _mast_ec_slow
