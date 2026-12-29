#!/usr/bin/env python3
# Copyright 2026 MetalSharp
# SPDX-License-Identifier: AGPL-3.0-only
"""tests/everyday/nodes.py FILE...: the nodes of XML files as Python's reader (Expat) gives them, in the form of xml.exe FILE.... Both are
made alike first by plain(): the declaration, attributes that declare namespaces and the white space outside the element are left out, and an error is one, whatever its number."""
import re
import sys
import xml.parsers.expat

XML = 'http://www.w3.org/XML/1998/namespace'


def shown(text):
    units = text.encode('utf-16-le', 'surrogatepass')
    return ''.join(chr(u) if 32 <= u < 127 and u != 92 else '\\%04x' % u for u in (units[i] | units[i + 1] << 8 for i in range(0, len(units), 2)))


def nodes(path):
    out, text, stack = [], [], []

    def name(n):
        parts = n.split('\x01')
        return ('', parts[0], '') if len(parts) == 1 else (parts[0], parts[1], parts[2] if len(parts) > 2 else ('xml' if parts[0] == XML else ''))

    def flush():
        if text and stack:
            t = ''.join(text)
            out.append('%d:%d ||%s' % (len(stack), 3 if t.strip(' \t\r\n') else 13, shown(t)))
        del text[:]

    def start(n, attributes):
        flush()
        space, local, prefix = name(n)
        qualified = prefix + ':' + local if prefix else local
        line = '%d:1 %s|%s|' % (len(stack), shown(space), shown(qualified))
        rows = []
        for a, v in zip(attributes[::2], attributes[1::2]):
            s, l, p = name(a)
            rows.append(' [%s|%s|%s=%s]' % (shown(s), shown(p), shown(l), shown(v)))
        out.append(line + ''.join(rows))
        stack.append((space, qualified))

    def end(n):
        flush()
        space, qualified = stack[-1]
        out.append('%d:15 %s|%s|' % (len(stack), shown(space), shown(qualified)))
        stack.pop()

    def comment(t):
        flush()
        out.append('%d:8 ||%s' % (len(stack), shown(t)))

    def instruction(target, data):
        flush()
        out.append('%d:7 |%s|%s' % (len(stack), shown(target), shown(data)))

    def cdata():
        flush()

    def cdata_end():
        if text:
            out.append('%d:4 ||%s' % (len(stack), shown(''.join(text))))
        del text[:]
    p = xml.parsers.expat.ParserCreate(namespace_separator='\x01')
    p.namespace_prefixes = True
    p.ordered_attributes = True
    p.buffer_text = True
    p.StartElementHandler, p.EndElementHandler, p.CharacterDataHandler = start, end, text.append
    p.CommentHandler, p.ProcessingInstructionHandler = comment, instruction
    p.StartCdataSectionHandler, p.EndCdataSectionHandler = cdata, cdata_end
    with open(path, 'rb') as f:
        try:
            p.ParseFile(f)
        except (xml.parsers.expat.ExpatError, LookupError):
            return None
    return out


def plain(lines):
    """xml.exe's lines without what Expat has no node for. An empty element gets its end."""
    out = []
    for line in lines:
        if re.match(r'0:(17|10|13) ', line):
            continue
        # The mark of an attribute that has its value from the DOCTYPE.
        line = re.sub(r'\*\](?= \[|/?$)', ']', line)
        line = re.sub(r' \[http://www\.w3\.org/2000/xmlns/\|(xmlns)?\|[^\]]*?=(?:[^\]]*)\]', '', line)
        m = re.match(r'(\d+):1 ([^ ]*)\|([^| ]*)\|/(.*)$', line)
        if m:
            out.append('%s:1 %s|%s|%s' % (m.group(1), m.group(2), m.group(3), m.group(4)))
            out.append('%d:15 %s|%s|' % (int(m.group(1)) + 1, m.group(2), m.group(3)))
        elif not re.match(r'\d+:4 \|\|$', line):
            out.append(line)
    return out


def main():
    answer, files, of = 0, {}, None
    for line in open(sys.argv[1], encoding='ascii').read().replace('\r', '').split('\n'):
        if line.startswith('# '):
            of = files.setdefault(line[2:], [])
        elif line and of is not None:
            of.append(line)
    count = 0
    for path in sys.argv[2:]:
        wanted, got = nodes(path), plain(files.get(path, []))
        refused = bool(got) and re.match(r'[0-9a-f]{8} at ', got[-1]) is not None
        if wanted is None or refused:
            # Which files are XML is alike too.
            if (wanted is None) != refused:
                print('%s: %s' % (path, got[-1:] if refused else 'no error'))
                answer = 1
            continue
        count += len(wanted)
        for i, (a, b) in enumerate(zip(wanted + [''] * len(got), got + [''] * len(wanted))):
            if a != b:
                print('%s, node %d: wanted\n  %s\ngot\n  %s' % (path, i, a[:300], b[:300]))
                answer = 1
                break
    print('%d files alike' % (len(sys.argv) - 2) if not answer else 'not alike')
    print('%d nodes' % count, file=sys.stderr)
    return answer


if __name__ == '__main__':
    sys.exit(main())
