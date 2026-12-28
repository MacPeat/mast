# Copyright 2026 MetalSharp
# SPDX-License-Identifier: AGPL-3.0-only

# state.py FILE...: in each of these, objects or archives of them, the section __data gets the name __mast, so that ios/entry.c finds all
# of the runtime's state in one place and can set it back for the next program.
import struct
import sys


def rename(data, start):
    count, at = struct.unpack_from("<I", data, start + 16)[0], start + 32
    for _ in range(count):
        kind, size = struct.unpack_from("<II", data, at)
        if kind == 0x19:  # LC_SEGMENT_64
            for i in range(struct.unpack_from("<I", data, at + 64)[0]):
                section = at + 72 + 80 * i
                if data[section:section + 32].split(b"\0")[0] == b"__data":
                    data[section:section + 16] = b"__mast".ljust(16, b"\0")
        at += size


for path in sys.argv[1:]:
    data = bytearray(open(path, "rb").read())
    if data[:8] == b"!<arch>\n":
        at = 8
        while at < len(data):
            size = int(data[at + 48:at + 58])
            # Of BSD's kind the member's name comes first, with its size in the header.
            name = data[at:at + 16].decode()
            start = at + 60 + (int(name[3:]) if name.startswith("#1/") else 0)
            if data[start:start + 4] == b"\xcf\xfa\xed\xfe":
                rename(data, start)
            at += 60 + size + (size & 1)
    else:
        rename(data, 0)
    open(path, "wb").write(data)
