#!/usr/bin/env python3
"""mkmod.py ELF MOD: turns a module linked by ld --emit-relocs into a BREW .mod image.

The .mod is the raw image (from the link base to __image_end) followed by the fix-up table the entry
stub (rt/entry.S) uses when the module is loaded away from its link address: one word per absolute
address in the image (every R_ARM_ABS32 relocation), holding that word's offset from the base. The
stub's reloc_offset / reloc_count words are filled in. The relocations inside .text.entry are not
listed: the stub's own literal of the link base is how it computes the difference.

Only the standard library is used (no pyelftools)."""
import struct
import sys

R_ARM_ABS32 = 2
SHT_REL = 9
SHT_SYMTAB = 2


def die(msg):
    sys.stderr.write('mkmod: %s\n' % msg)
    sys.exit(1)


def read_elf(path):
    data = open(path, 'rb').read()
    if data[:4] != b'\x7fELF' or data[4] != 1 or data[5] != 1:
        die('%s: not a little-endian ELF32 file' % path)
    (e_shoff, e_shentsize, e_shnum, e_shstrndx) = (struct.unpack_from('<I', data, 0x20)[0],
                                                   struct.unpack_from('<H', data, 0x2e)[0],
                                                   struct.unpack_from('<H', data, 0x30)[0],
                                                   struct.unpack_from('<H', data, 0x32)[0])
    sections = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        (sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_info,
         sh_addralign, sh_entsize) = struct.unpack_from('<10I', data, off)
        sections.append(dict(name=sh_name, type=sh_type, flags=sh_flags, addr=sh_addr, offset=sh_offset,
                             size=sh_size, link=sh_link, info=sh_info, entsize=sh_entsize))
    strtab = sections[e_shstrndx]
    for s in sections:
        start = strtab['offset'] + s['name']
        end = data.index(b'\0', start)
        s['name'] = data[start:end].decode('ascii')
    return data, sections


def symbols(data, sections):
    out = {}
    for s in sections:
        if s['type'] != SHT_SYMTAB:
            continue
        names = sections[s['link']]
        for off in range(s['offset'], s['offset'] + s['size'], 16):
            st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from('<IIIBBH', data, off)
            start = names['offset'] + st_name
            name = data[start:data.index(b'\0', start)].decode('ascii')
            if name:
                out[name] = st_value
    return out


def main():
    if len(sys.argv) != 3:
        die('usage: mkmod.py module.elf module.mod')
    elf_path, mod_path = sys.argv[1], sys.argv[2]
    data, sections = read_elf(elf_path)
    syms = symbols(data, sections)
    for needed in ('__image_base', '__image_end', 'reloc_offset', 'reloc_count', '_mod_entry', '_mod_entry_end'):
        if needed not in syms:
            die('%s: no symbol %s' % (elf_path, needed))
    base, end = syms['__image_base'], syms['__image_end']
    if syms['_mod_entry'] != base:
        die('the entry stub is at 0x%08x, not at the image base 0x%08x' % (syms['_mod_entry'], base))

    # the image: the one loaded section that starts at the base
    text = [s for s in sections if s['addr'] == base and s['flags'] & 2 and s['type'] == 1]
    if len(text) != 1:
        die('expected one allocated section at the base, found %d' % len(text))
    text = text[0]
    if text['addr'] + text['size'] != end:
        die('.text ends at 0x%08x, __image_end is 0x%08x' % (text['addr'] + text['size'], end))
    image = bytearray(data[text['offset']:text['offset'] + text['size']])

    # the entry stub, whose relocations are skipped (its literal of the link base must stay as linked)
    entry_lo, stub_end = syms['_mod_entry'], syms['_mod_entry_end']

    offsets = set()
    other = {}
    for s in sections:
        if s['type'] != SHT_REL:
            continue
        for off in range(s['offset'], s['offset'] + s['size'], 8):
            r_offset, r_info = struct.unpack_from('<II', data, off)
            r_type = r_info & 0xff
            if not (base <= r_offset < end):
                continue
            if r_type != R_ARM_ABS32:
                other[r_type] = other.get(r_type, 0) + 1
                continue
            if entry_lo <= r_offset < stub_end:
                continue
            offsets.add(r_offset - base)
    # relocation types that are resolved at link time and need no fix-up: PC-relative branches and
    # loads, R_ARM_REL32 (3), the `symbol - label` words of rt/swv_vtables.S, and R_ARM_V4BX (40), the
    # assembler's marker on every `bx` (the C++ build keeps it; nothing to fix up)
    pc_relative = {3, 28, 29, 10, 24, 25, 26, 27, 40, 43, 44, 45, 46, 47, 48, 51}
    unexpected = {t: n for t, n in other.items() if t not in pc_relative}
    if unexpected:
        die('relocation types that are not R_ARM_ABS32 nor PC-relative: %s' % unexpected)

    # append the table, fill the stub's words
    while len(image) % 4:
        image.append(0)
    table_offset = len(image)
    offsets = sorted(offsets)
    for o in offsets:
        image += struct.pack('<I', o)
    struct.pack_into('<I', image, syms['reloc_offset'] - base, table_offset)
    struct.pack_into('<I', image, syms['reloc_count'] - base, len(offsets))
    open(mod_path, 'wb').write(image)
    print('%s: %d bytes of image + %d fix-up words = %d bytes' % (mod_path, table_offset, len(offsets),
                                                                 len(image)))


if __name__ == '__main__':
    main()
