#!/usr/bin/env python3
# Copyright 2026 MetalSharp
# SPDX-License-Identifier: AGPL-3.0-only
#
# digest.py FILE: what ImageGetDigestStream of the file should give, by the pages on it and on the PE format, as system.c says it. That
# the import address table and the bound imports are what goes without flag 4 is Mast's reading of the page.
import struct, sys
b = open(sys.argv[1], 'rb').read()
u32 = lambda at: struct.unpack_from('<I', b, at)[0]
nt = u32(60); count, extra = struct.unpack_from('<H', b, nt + 6)[0], struct.unpack_from('<H', b, nt + 20)[0]
entries = nt + 24 + (96 if b[nt + 24:nt + 26] == b'\x0b\x01' else 112)
sections = [struct.unpack_from('<IIII', b, nt + 24 + extra + 40 * i + 8) for i in range(count)]
entry = lambda i: (u32(entries + 8 * i), u32(entries + 8 * i + 4))
def place(address):
    return next((address - v + p for _, v, n, p in sections if v <= address < v + n), None)
def part(i):
    at, n = entry(i)
    return set(range(place(at), place(at) + n)) if n and place(at) is not None else set()
never = set(range(nt + 88, nt + 92)) | set(range(entries + 32, entries + 40)) | set(range(entry(4)[0], sum(entry(4))))
resources, debug, table = part(2), part(6), entry(6)
for i in range(table[1] // 28):
    d = place(table[0]) + 28 * i
    debug |= set(range(u32(d + 24), u32(d + 24) + u32(d + 16)))
imports = part(12) | set(range(entry(11)[0], sum(entry(11))))
end = min(len(b), max([u32(nt + 84)] + [p + n for _, _, n, p in sections if n]))
for level in range(8):
    out = never | (set() if level & 4 else imports)
    order = [i for i in range(end) if i not in out and i not in resources and i not in debug]
    if level & 2: order += [i for i in sorted(resources) if i not in out]
    if level & 1: order += [i for i in sorted(debug) if i not in out]
    h = 0xCBF29CE484222325
    for i in order: h = (h ^ b[i]) * 0x100000001B3 & 0xFFFFFFFFFFFFFFFF
    print('%d: 1 %016x %d' % (level, h, len(order)))
print('stopped: 0, bad level: 0 87, no handle: 0')
