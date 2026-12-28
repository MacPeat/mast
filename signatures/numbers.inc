// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// What kind of number and which sign, as in crt_math.rt. guest.s and guest32.s fetch the argument.
// Only whether the low word of a double is zero matters. Keep that in the last bit of the high one.
.macro DOUBLE_KIND
    DOUBLE_BITS
    xor eax, eax
    test ecx, ecx
    setne al
    or edx, eax
.endm

// Zero, subnormal, normal, infinity and NaN give 0, -2, -1, 1 and 2.
.macro FP_CLASS normal, infinity
    and edx, 0x7FFFFFFF
    mov eax, -1
    cmp edx, \normal
    jb 1f
    cmp edx, \infinity
    jb 2f
    mov eax, 0
    seta al
    inc eax
    ret
1:  mov eax, -2
    test edx, edx
    cmovz eax, edx
2:  ret
.endm
QUICK _fdclass
    FLOAT_BITS
    FP_CLASS 0x00800000, 0x7F800000
.irp name, _dclass, _ldclass
QUICK \name
    DOUBLE_KIND
    FP_CLASS 0x00100000, 0x7FF00000
.endr

.irp name, _fdsign, _dsign, _ldsign
QUICK \name
    .ifc \name, _fdsign
    FLOAT_BITS
    .else
    DOUBLE_BITS
    .endif
    mov eax, edx
    shr eax, 16
    and eax, 0x8000
    ret
.endr
.irp name, _finitef, _isnanf
QUICK \name
    FLOAT_BITS
    and edx, 0x7FFFFFFF
    xor eax, eax
    cmp edx, 0x7F800000
    .ifc \name, _finitef
    setb al
    .else
    seta al
    .endif
    ret
.endr

// From zero to infinity the positive kinds have bits 6 to 9, the negative ones 5 down to 2.
// For a NaN the top bit of the fraction tells a quiet one (bit 1) from a signalling one (bit 0).
QUICK _fpclass
    DOUBLE_KIND
    mov eax, edx
    and eax, 0x7FFFFFFF
    mov ecx, 9
    cmp eax, 0x7FF00000
    ja 3f
    je 1f
    mov ecx, 8
    cmp eax, 0x00100000
    jae 1f
    mov ecx, 7
    cmp eax, 1
    sbb ecx, 0
1:  test edx, edx
    jns 2f
    neg ecx
    add ecx, 11
2:  mov eax, 1
    shl eax, cl
    ret
3:  shr eax, 19
    and eax, 1
    inc eax
    ret
