// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// The program's functions and objects as a bridge's native code sees them on iOS. On the Mac native code gets the
// address in the program, its call there is a fault, and host/bridge.c goes on from that. iOS ends an app that jumps to
// memory it can't run, before any handler, unless a debugger has been at it. So a bridge gets addresses of the app's own
// code: for a function a door, and for an object a face, which has the object and a vtable of thunks.

#include "held.h"

#include <os/lock.h>
#include <stdlib.h>
#include <string.h>

#define DOORS 4096
#define FACES 1024
#define STRING(x) #x
#define TEXT(x) STRING(x)
extern const char mast_ios_doors[], mast_ios_doors_end[], mast_ios_face[];
extern int mast_ios_is_guests(uint64_t at);
__attribute__((used)) static uint64_t behind[DOORS];
__asm__(".text\n.p2align 2\n"
        ".globl _mast_ios_doors, _mast_ios_doors_end\n_mast_ios_doors:\n.set door, 0\n.rept " TEXT(DOORS) "\n mov w17, #door\n b Ldoor\n.set door, door + 1\n.endr\n_mast_ios_doors_end:\n"
        "Ldoor: adrp x16, _behind@PAGE\n add x16, x16, _behind@PAGEOFF\n ldr x16, [x16, x17, lsl #3]\n b _mast_guest_entry\n"
        // A method: the object behind the face, and the function in its vtable.
        "Lfaces_of_ios:\n.set door, 0\n.rept " TEXT(FACES) "\n mov w17, #door\n b Lmethod\n.set door, door + 1\n.endr\n"
        "Lmethod: ldr x0, [x0, #8]\n cbz x0, Lgone\n ldr x16, [x0]\n ldr x16, [x16, x17, lsl #3]\n b _mast_guest_entry\n"
        // Its program is over: nothing is left to call, and the answer is that all is well.
        "Lgone: ret\n"
        ".section __DATA_CONST,__const\n.p2align 3\n.globl _mast_ios_face\n_mast_ios_face:\n.set door, 0\n.rept " TEXT(FACES) "\n .quad Lfaces_of_ios + door * 8\n.set door, door + 1\n.endr\n.text\n");

typedef struct Face { const void *vtable; uint64_t object; struct Face *next; } Face;
static Face *faces[1024];
static unsigned doors;
static os_unfair_lock lock = OS_UNFAIR_LOCK_INIT;

// Of a function or an object of the program's what native code may have, and of anything else the same.
uint64_t mast_ios_door(uint64_t function) {
    if (!function || !mast_ios_is_guests(function)) return function;
    uint64_t door = 0;
    os_unfair_lock_lock(&lock);
    unsigned i = 0;
    while (i < doors && behind[i] != function) i++;
    if (i == doors && doors < DOORS) behind[doors++] = function;
    if (i < DOORS) door = (uint64_t)mast_ios_doors + i * 8;
    os_unfair_lock_unlock(&lock);
    return door;
}
uint64_t mast_ios_face_of(uint64_t object) {
    if (!object || !mast_ios_is_guests(object)) return object;
    os_unfair_lock_lock(&lock);
    Face **first = &faces[(object >> 4 ^ object >> 14) & 1023], *f = *first;
    while (f && f->object != object) f = f->next;
    if (!f && (f = malloc(sizeof *f))) {
        *f = (Face){mast_ios_face, object, *first};
        *first = f;
    }
    os_unfair_lock_unlock(&lock);
    return (uint64_t)f;
}
// And back: a door's function, a face's object, and anything else as it is.
uint64_t mast_ios_behind(uint64_t at) {
    if (at - (uint64_t)mast_ios_doors < (uint64_t)(mast_ios_doors_end - mast_ios_doors)) return behind[(at - (uint64_t)mast_ios_doors) / 8];
    // Nothing of iOS is below 4 GB, so such a number is one that a program made up.
    if (!(at >> 32) || at & 7 || at >> 47 || mast_ios_is_guests(at)) return at;
    return *(const void **)at == mast_ios_face ? ((Face *)at)->object : at;
}
// At the end of a program: its functions and objects are gone. Native code may still have a face, and calls its Release later,
// so those stay with nothing behind them.
void mast_ios_close_doors(void) {
    os_unfair_lock_lock(&lock);
    for (int i = 0; i < 1024; i++) { for (Face *f = faces[i]; f; f = f->next) f->object = 0; faces[i] = 0; }
    memset(behind, 0, sizeof behind);
    doors = 0;
    os_unfair_lock_unlock(&lock);
}
