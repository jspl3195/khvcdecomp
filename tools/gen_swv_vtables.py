#!/usr/bin/env python3
"""gen_swv_vtables.py: writes rt/swv_vtables.S and swv_vtables.h from the original swv21brew.mod.

The engine's static class vtables, 0x01001DAC - 0x01002893 of swv21brew.mod, are ARM ADS C++ output built
with read-only position independence: each entry is the method's offset from the start of the table the
object stores (its vptr), and this-adjusting thunks (`sub r0, r0, #4` / `b method`) sit between the tables
for the slots reached through an object's secondary (+4) pointer. Standard C cannot write such tables (the
difference of two addresses is not a constant expression), so the whole block is one assembly file whose
words are `method - TABLE` (an R_ARM_REL32 the linker resolves: no load-time fix-up, as in the original)
and whose thunks are the two instructions. The block's layout (every word and its offset) is the
original's, since the C computes secondary pointers as `TABLE + 8`.

Usage: tools/gen_swv_vtables.py path/to/original/swv21brew.mod
Reads swv21brew.c for the function banners (the method names by address); writes rt/swv_vtables.S and
swv_vtables.h (the `extern const int32 VTABLE_<address>[n]` declarations swv21brew.c uses). The tables the
C refers to are the VTABLE_<address> names found in swv21brew.c (and, before that rename, the PC-relative
literal macros of swv21brew.h whose value + pc lies in the block). Every word must resolve to a function
start, a thunk or a table label: the script stops otherwise.
"""
import bisect
import collections
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
BASE = 0x01000000
LO, HI = 0x01001DAC, 0x01002894   # the block: after debug_write_char, before AEEClsCreateInstance


def main(mod_path):
    image = open(mod_path, 'rb').read()
    c = open(os.path.join(ROOT, 'swv21brew.c'), encoding='utf-8').read()
    h = open(os.path.join(ROOT, 'swv21brew.h'), encoding='utf-8').read()

    def word(a):
        return struct.unpack_from('<I', image, a - BASE)[0]

    # ---- the functions, by address, from the banners
    banners = sorted((int(m.group(1), 16), m.group(2)) for m in
                     re.finditer(r'^/\* ==== (0x[0-9A-F]{8})  \(file offset 0x[0-9A-F]+\)  (\S+) ', c, re.M))
    starts = [a for a, _ in banners]
    names = dict(banners)
    symbols = dict(banners)   # address -> assembly symbol

    # ---- the tables the C stores (its vptr values)
    referenced = set(int(m.group(1), 16) for m in re.finditer(r'\bVTABLE_([0-9A-F]{8})\b', c + h))
    if not referenced:   # before the rename: the PC-relative literal macros
        code = re.sub(r'/\*.*?\*/', '', c, flags=re.S)
        defs = {m.group(1): int(m.group(2), 16) for m in re.finditer(r'^#define (\w+) +(0x[0-9A-Fa-f]+)', h, re.M)}
        for m in re.finditer(r'\b([A-Z][A-Z0-9_]+) \+ (0x10[0-9a-f]{5})\b', code):
            if m.group(1) in defs:
                referenced.add((defs[m.group(1)] + int(m.group(2), 16)) & 0xffffffff)
    referenced = sorted(t for t in referenced if LO <= t < HI)
    if not referenced:
        sys.exit('no table references found in swv21brew.c')

    # ---- the code between the tables: this-adjusting thunks (sub r0, r0, #imm / b method)
    insn = set(a for a in range(LO, HI, 4) if (word(a) >> 28) == 0xe)
    thunks = {}   # address -> (adjustment, target)
    for a in sorted(insn):
        x = word(a)
        if (x & 0x0fff0000) == 0x02400000 and a + 4 in insn and (word(a + 4) & 0x0f000000) == 0x0a000000:
            y = word(a + 4)
            off = y & 0xffffff
            off = off - 0x1000000 if off & 0x800000 else off
            target = (a + 12 + off * 4) & 0xffffffff
            imm, rot = x & 0xff, ((x >> 8) & 0xf) * 2
            imm = ((imm >> rot) | (imm << (32 - rot))) & 0xffffffff
            if target not in names:
                sys.exit('thunk at 0x%08x branches to 0x%08x, not a function start' % (a, target))
            thunks[a] = (imm, target)
            symbols[a] = '.Lthunk_%x' % a
    for a in insn:
        if a not in thunks and a - 4 not in thunks:
            sys.exit('instruction at 0x%08x is not part of a thunk' % a)

    # ---- the secondary tables: a table whose first word (relative to itself) is a thunk and whose
    #      second, when it has one, is a function; they lie inside a class's table group
    secondary = set()
    for p in range(LO, HI, 4):
        if p in insn:
            continue
        t0 = (p + word(p)) & 0xffffffff
        if t0 not in thunks:
            continue
        t1 = (p + word(p + 4)) & 0xffffffff if p + 4 < HI and p + 4 not in insn else None
        if t1 in names or t1 in thunks:
            secondary.add((p, 2))   # [thunk, method]: the +4 pointer's two slots
        else:
            secondary.add((p, 1))   # [thunk] alone: a further base's one slot
    sec_start = {p: n for p, n in secondary}
    primary = [t for t in referenced if t not in sec_start]

    def base_of(a):
        for p, n in secondary:
            if p <= a < p + 4 * n:
                return p
        i = bisect.bisect_right(primary, a) - 1
        return primary[i]

    # ---- labels: every referenced table, every secondary table
    labels = {}
    for t in referenced:
        labels[t] = 'VTABLE_%08X' % t
    for p in sec_start:
        labels.setdefault(p, '.Lsub_%x' % p)
    symbols.update(labels)

    # ---- resolve every word
    entries = {}
    bad = []
    for a in range(LO, HI, 4):
        if a in insn:
            continue
        b = base_of(a)
        target = (b + word(a)) & 0xffffffff
        if target not in symbols:
            i = bisect.bisect_right(starts, target) - 1
            bad.append('0x%08x (table 0x%08x +0x%x): 0x%08x = %s+0x%x' % (a, b, a - b, target, names[starts[i]], target - starts[i]))
        entries[a] = (b, target)
    if bad:
        sys.exit('unresolved vtable words:\n  ' + '\n  '.join(bad))

    # ---- which C function stores each referenced table (its class), for the comments
    users = collections.defaultdict(set)
    banner_pos = [(m.start(), m.group(2)) for m in
                  re.finditer(r'^/\* ==== (0x[0-9A-F]{8})  \(file offset 0x[0-9A-F]+\)  (\S+) ', c, re.M)]
    bpos = [p for p, _ in banner_pos]
    for m in re.finditer(r'\bVTABLE_([0-9A-F]{8})\b', c):
        i = bisect.bisect_right(bpos, m.start()) - 1
        if i >= 0:
            users[int(m.group(1), 16)].add(banner_pos[i][1])

    # ---- the assembly
    out = []
    w = out.append
    w('@ rt/swv_vtables.S: the engine\'s static class vtables, 0x01001DAC - 0x01002893 of swv21brew.mod.')
    w('@ Generated by tools/gen_swv_vtables.py from the original module; do not edit by hand.')
    w('@')
    w('@ ARM ADS C++ output built with read-only position independence: each entry is the method\'s offset')
    w('@ from the start of the table the object stores (the C calls a slot as')
    w('@ `(*(code *)(*(int32 *)(vtable + slot) + vtable))(object, ...)`), so the words are `method - TABLE`,')
    w('@ which the linker resolves (R_ARM_REL32): no load-time fix-up, as in the original. A class whose')
    w('@ objects carry a second pointer (+4, TABLE + 8 or another offset) has a two-slot table there,')
    w('@ [destructor, GetType], reached with the +4 pointer, so those two words lead to thunks that take')
    w('@ 4 off r0 and branch to the method. The layout (every word and its offset) is the original\'s.')
    w('@ Written in C these tables would need the difference of two addresses as an initializer, which')
    w('@ C does not have; see README.md "Building".')
    w('')
    w('        .syntax unified')
    w('        .arm')
    w('        .section .text.swv_vtables, "ax", %progbits')
    w('        .p2align 2')
    a = LO
    while a < HI:
        if a in thunks:
            imm, target = thunks[a]
            w('%s:' % symbols[a])
            w('        sub r0, r0, #%d' % imm)
            w('        b %s' % names[target])
            a += 8
            continue
        if a in labels:
            name = labels[a]
            if a in referenced:
                w('')
                who = ', '.join(sorted(users[a])) if users[a] else 'swv21brew.c'
                kind = 'secondary table (%d slot%s)' % (sec_start[a], 's' if sec_start[a] > 1 else '') if a in sec_start else 'table'
                line = '@ 0x%08X: %s, stored by' % (a, kind)
                for u in who.split(' '):
                    if len(line) + len(u) + 1 > 107:
                        w(line)
                        line = '@  '
                    line += ' ' + u
                w(line)
                w('        .global %s' % name)
                w('        .type %s, %%object' % name)
            w('%s:' % name)
        b, target = entries[a]
        w('        .word %s - %s   @ +0x%02x' % (symbols[target], labels[b], a - b))
        a += 4
    w('')
    for t in referenced:
        w('        .size %s, %d' % (labels[t], 4 * table_len(t, referenced, insn, HI)))
    w('')
    open(os.path.join(ROOT, 'rt', 'swv_vtables.S'), 'w', newline='\n').write('\n'.join(out))

    # ---- the header
    hdr = []
    hdr.append('/* swv_vtables.h: the engine\'s static class vtables (rt/swv_vtables.S, generated by')
    hdr.append('   tools/gen_swv_vtables.py from the original module), as swv21brew.c stores them into objects:')
    hdr.append('   `*(uint32 *)object = (uint32)VTABLE_<address>`. Each is an array of the methods\' offsets from the')
    hdr.append('   table\'s start (ARM ADS read-only position independence); the slots and their methods are listed')
    hdr.append('   here from the original module, +0x00 first. A declaration\'s length is the whole table, thunk code')
    hdr.append('   between tables excluded. */')
    hdr.append('#ifndef SWV_VTABLES_H')
    hdr.append('#define SWV_VTABLES_H')
    hdr.append('')
    for t in referenced:
        n = table_len(t, referenced, insn, HI)
        slots = []
        a = t
        while a < t + 4 * n:
            b, target = entries[a]
            what = (symbols[target] if not symbols[target].startswith('.L') else
                    ('thunk -> %s' % names[thunks[target][1]] if target in thunks else 'table 0x%08X' % target))
            if b != t:   # a word of the enclosing table (relative to it), or of a secondary table inside
                what = '(%s +0x%02x) %s' % (labels.get(b, '0x%08X' % b), a - b, what)
            slots.append('+0x%02x %s' % (a - t, what))
            a += 4
        who = ', '.join(sorted(users[t])) if users[t] else 'swv21brew.c'
        line = '/* 0x%08X, stored by ' % t
        for i, u in enumerate((who + ':').split(' ')):
            if len(line) + len(u) + 1 > 105:
                hdr.append(line.rstrip())
                line = '   '
            line += u + ' '
        hdr.append(line.rstrip())
        line = '  '
        for s in slots:
            if len(line) + len(s) + 2 > 105:
                hdr.append(line.rstrip())
                line = '  '
            line += s + ', '
        hdr.append(line.rstrip(', ') + ' */')
        hdr.append('extern const int32 VTABLE_%08X[%d];' % (t, n))
    hdr.append('')
    hdr.append('#endif')
    hdr.append('')
    open(os.path.join(ROOT, 'swv_vtables.h'), 'w', newline='\n').write('\n'.join(hdr))
    print('rt/swv_vtables.S: %d tables (%d stored by the C), %d thunks, %d words' % (
        len(labels), len(referenced), len(thunks), len(entries)))


def table_len(t, referenced, insn, hi):
    """Words from table t to the next referenced table or thunk code."""
    a = t
    nxt = next((x for x in referenced if x > t), hi)
    while a < nxt and a not in insn:
        a += 4
    return (a - t) // 4


if __name__ == '__main__':
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1])
