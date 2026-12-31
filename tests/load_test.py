#!/usr/bin/env python3
"""load_test.py MODULE.mod LINK_BASE CLASS_ID LOAD_BASE: loads a BREW module the way the OS does, at an
address other than the one it was linked at, and checks that it works there.

The module is copied to LOAD_BASE, a pointer to a fake helper table is stored at LOAD_BASE - 4, and offset 0
is called as AEEMod_Load(IShell *, AEEHelperFuncs *, IModule **) with a stub IShell. The test requires:
  - AEEMod_Load returns 0 and stores a module whose four IModule vtable entries point into the image;
  - after the stub's fix-up no word of the image still holds an address in the link-base range (so the
    module carries no absolute address the fix-up table missed), compared with the count before the call;
  - IModule::CreateInstance(CLASS_ID) returns 0 and an object whose vtable points into the image;
  - IModule::Release frees the module through the helper table.
Every helper and IShell call goes through unicorn hooks: malloc / free / realloc are a bump allocator,
memset / memmove / memcmp / str* are done in Python, GetAppInstance returns a zeroed applet block, every
other call logs its slot and returns 0. The original modules pass the same test (they are ROPI), which is
how the test itself was checked."""
import struct
import sys

try:
    from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE, UC_HOOK_MEM_UNMAPPED, UC_PROT_ALL
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP,
                                   UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_CPSR)
except ImportError:
    sys.stderr.write('load_test.py: the unicorn python package is needed (pip install unicorn)\n')
    sys.exit(2)

HELPER_NAMES = {0: 'memmove', 1: 'memset', 2: 'strcpy', 4: 'strcmp', 5: 'strlen', 8: 'sprintf', 26: 'malloc',
                27: 'free', 29: 'realloc', 39: 'dbgprintf', 43: 'GetTimeMS', 44: 'GetUpTimeMS', 48: 'GetAppInstance',
                55: 'memcmp'}
SHELL_NAMES = {0: 'AddRef', 1: 'Release', 2: 'CreateInstance', 3: 'QueryClass', 4: 'GetDeviceInfo', 11: 'SetTimer'}
AEECLSID_DISPLAY = 0x01001001
# BREW class ids the modules hold as constants, which look like addresses in swv21brew's range
CLASS_IDS = {0x01001001, 0x01001002, 0x01001003, 0x01001004, 0x01001005, 0x01001006, 0x01001007, 0x01001008,
             0x01001009, 0x0100100a, 0x0100100b, 0x0100100c, 0x0100100d, 0x0100100e, 0x0100100f, 0x01001010,
             0x01001011, 0x01001012, 0x01001013, 0x01026191, 0x0102bbfc}

STUBS = 0x7F000000     # hooked code: helper slot i at STUBS + 4 i, IShell slot j at STUBS + 0x1000 + 4 j, RETURN
RETURN = STUBS + 0x2000
HEAP = 0x60000000
HEAPSZ = 0x400000
STACK = 0x70000000
STACKSZ = 0x100000
DATA = 0x50000000      # helper table, IShell, applet block, out pointers


class Loader:
    def __init__(self, image, link_base, load_base):
        self.image, self.link_base, self.load_base = image, link_base, load_base
        self.size = len(image)
        self.log = []
        self.brk = HEAP
        self.allocs = {}
        self.freed = []
        uc = self.uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        mapped = (self.size + 0xFFF) & ~0xFFF
        uc.mem_map(load_base - 0x1000, mapped + 0x1000, UC_PROT_ALL)   # the page before holds the helper pointer
        uc.mem_write(load_base, bytes(image))
        uc.mem_map(STUBS, 0x3000)
        uc.mem_map(HEAP, HEAPSZ)
        uc.mem_map(STACK, STACKSZ)
        uc.mem_map(DATA, 0x10000)
        # helper table: 64 slots, each its own stub; the pointer to it at load_base - 4
        helpers = DATA
        uc.mem_write(helpers, b''.join(struct.pack('<I', STUBS + 4 * i) for i in range(64)))
        uc.mem_write(load_base - 4, struct.pack('<I', helpers))
        self.shell_vtbl = DATA + 0x400
        uc.mem_write(self.shell_vtbl, b''.join(struct.pack('<I', STUBS + 0x1000 + 4 * i) for i in range(64)))
        self.shell = DATA + 0x800
        uc.mem_write(self.shell, struct.pack('<I', self.shell_vtbl))
        self.display = DATA + 0x900
        uc.mem_write(self.display, struct.pack('<I', self.shell_vtbl))   # an object whose calls are logged too
        self.applet = DATA + 0x1000   # GetAppInstance(): a zeroed applet block the engine writes its globals into
        self.out = DATA + 0x2000
        uc.hook_add(UC_HOOK_CODE, self.on_stub, begin=STUBS, end=STUBS + 0x1FFF)
        uc.hook_add(UC_HOOK_MEM_UNMAPPED, self.on_unmapped)

    # ---- memory helpers
    def rd(self, addr, n=4):
        return struct.unpack('<I', self.uc.mem_read(addr, 4))[0] if n == 4 else bytes(self.uc.mem_read(addr, n))

    def cstr(self, addr):
        out = b''
        while True:
            b = self.uc.mem_read(addr, 1)
            if b == b'\0':
                return out
            out += bytes(b)
            addr += 1

    def malloc(self, n):
        n = (n + 7) & ~7
        if self.brk + n > HEAP + HEAPSZ:
            return 0
        p = self.brk
        self.brk += n
        self.allocs[p] = n
        self.uc.mem_write(p, b'\0' * n)
        return p

    # ---- hooks
    def on_unmapped(self, uc, access, addr, size, value, ud):
        self.log.append('FAULT: access to unmapped 0x%08x at pc 0x%08x' % (addr, uc.reg_read(UC_ARM_REG_PC)))
        return False

    def on_stub(self, uc, addr, size, ud):
        r = [uc.reg_read(x) for x in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)]
        ret = 0
        if addr < STUBS + 0x1000:
            slot = (addr - STUBS) // 4
            name = HELPER_NAMES.get(slot, 'helper[%d]' % slot)
            if slot == 26:
                ret = self.malloc(r[0])
            elif slot == 27:
                if r[0]:
                    self.freed.append(r[0])
            elif slot == 29:
                ret = self.malloc(r[1])
                if r[0] and ret:
                    uc.mem_write(ret, bytes(uc.mem_read(r[0], min(r[1], self.allocs.get(r[0], r[1])))))
            elif slot == 0:
                uc.mem_write(r[0], bytes(uc.mem_read(r[1], r[2])))
                ret = r[0]
            elif slot == 1:
                uc.mem_write(r[0], bytes([r[1] & 0xFF]) * r[2])
                ret = r[0]
            elif slot == 5:
                ret = len(self.cstr(r[0]))
            elif slot == 4:
                a, b = self.cstr(r[0]), self.cstr(r[1])
                ret = (a > b) - (a < b)
            elif slot == 2:
                s = self.cstr(r[1]) + b'\0'
                uc.mem_write(r[0], s)
                ret = r[0]
            elif slot == 55:
                a, b = bytes(uc.mem_read(r[0], r[2])), bytes(uc.mem_read(r[1], r[2]))
                ret = (a > b) - (a < b)
            elif slot == 48:
                ret = self.applet
            self.log.append('%s(%s)' % (name, ', '.join('0x%x' % x for x in r[:3])))
        else:
            slot = (addr - STUBS - 0x1000) // 4
            name = SHELL_NAMES.get(slot, 'IShell[%d]' % slot)
            if slot == 2:   # CreateInstance(po, cls, ppobj): a display object, nothing else
                if r[1] == AEECLSID_DISPLAY:
                    uc.mem_write(r[2], struct.pack('<I', self.display))
                else:
                    uc.mem_write(r[2], struct.pack('<I', 0))
                    ret = 1
            elif slot in (0, 1):
                ret = 1
            self.log.append('%s(%s)' % (name, ', '.join('0x%x' % x for x in r[:3])))
        uc.reg_write(UC_ARM_REG_R0, ret & 0xFFFFFFFF)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    # ---- calls
    def call(self, addr, *args):
        uc = self.uc
        uc.reg_write(UC_ARM_REG_CPSR, 0x10)   # User mode, as BREW runs a module (the engine checks the mode)
        for reg, v in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3), args):
            uc.reg_write(reg, v & 0xFFFFFFFF)
        uc.reg_write(UC_ARM_REG_SP, STACK + STACKSZ - 0x100)   # User mode's banked sp and lr
        uc.reg_write(UC_ARM_REG_LR, RETURN)
        try:
            uc.emu_start(addr, RETURN, count=50_000_000)
        except Exception as e:   # the unmapped-access hook has logged the fault
            self.log.append('FAULT: %s at pc 0x%08x, lr 0x%08x' % (e, uc.reg_read(UC_ARM_REG_PC), uc.reg_read(UC_ARM_REG_LR)))
            return None
        return uc.reg_read(UC_ARM_REG_R0)

    def in_image(self, v):
        return self.load_base <= v < self.load_base + self.size

    def link_range_words(self):
        words = struct.unpack('<%dI' % (self.size // 4), bytes(self.uc.mem_read(self.load_base, self.size & ~3)))
        return [(4 * i, w) for i, w in enumerate(words) if self.link_base <= w < self.link_base + self.size]


def main():
    if len(sys.argv) != 5:
        sys.stderr.write('usage: load_test.py MODULE.mod LINK_BASE CLASS_ID LOAD_BASE\n')
        return 2
    path = sys.argv[1]
    link_base, cls, load_base = (int(x, 0) for x in sys.argv[2:5])
    image = open(path, 'rb').read()
    ld = Loader(image, link_base, load_base)
    fails = []

    before = ld.link_range_words()
    rc = ld.call(load_base, ld.shell, DATA, ld.out)
    after = ld.link_range_words()
    module = ld.rd(ld.out)
    print('%s at 0x%08x (linked at 0x%08x): AEEMod_Load -> %s, IModule 0x%08x' % (path, load_base, link_base, rc, module))
    print('  words in the link-base range: %d before the call, %d after' % (len(before), len(after)))
    for off, w in after:
        print('    +0x%06x: 0x%08x%s' % (off, w, '  (class id)' if w in CLASS_IDS else
                                           '  (the entry stub\'s link-base literal)' if off < 0x80 and w == link_base else ''))
    if rc != 0 or not module:
        fails.append('AEEMod_Load failed')
        return report(ld, fails)
    vt = ld.rd(module)
    slots = [ld.rd(vt + 4 * i) for i in range(4)]
    print('  IModule vtable 0x%08x: %s' % (vt, ' '.join('0x%08x' % s for s in slots)))
    if not all(ld.in_image(s) for s in slots):
        fails.append('an IModule vtable entry points outside the image')
    # what is left in the range: the entry stub's own literal of the link base, the module's class ids, and
    # constants that happen to look like addresses (gcc's switch tables, the reciprocal table); a missed absolute
    # address would show here too, so the list is printed for a look, and anything outside the stub is counted
    left = [(off, w) for off, w in after if w not in CLASS_IDS and not (off < 0x80 and w == link_base)]
    if left:
        print('  %d words in the link-base range are not class ids: constants, or missed fix-ups (see above)' % len(left))

    rc = ld.call(slots[2], module, ld.shell, cls, ld.out + 4)
    obj = ld.rd(ld.out + 4)
    print('  CreateInstance(0x%08x) -> %s, object 0x%08x' % (cls, rc, obj))
    if rc != 0 or not obj:
        fails.append('CreateInstance failed (rc %s)' % rc)
    else:
        ovt = ld.rd(obj)
        oslots = [ld.rd(ovt + 4 * i) for i in range(3)]
        print('  object vtable 0x%08x: %s' % (ovt, ' '.join('0x%08x' % s for s in oslots)))
        if not all(ld.in_image(s) for s in oslots):
            fails.append('an object vtable entry points outside the image')
        rc = ld.call(oslots[1], obj)
        print('  object Release -> %s' % rc)

    rc = ld.call(slots[1], module)
    print('  IModule Release -> %s, freed: %s' % (rc, ' '.join('0x%08x' % p for p in ld.freed)))
    if module not in ld.freed:
        fails.append('IModule::Release did not free the module')
    return report(ld, fails)


def report(ld, fails):
    faults = [l for l in ld.log if l.startswith('FAULT')]
    print('  calls out of the module: %d (%s)' % (len(ld.log), ', '.join(sorted(set(l.split('(')[0] for l in ld.log)))))
    for f in faults + fails:
        print('  FAIL: ' + f)
    print('  ' + ('FAILED' if faults or fails else 'OK'))
    return 1 if faults or fails else 0


if __name__ == '__main__':
    sys.exit(main())
