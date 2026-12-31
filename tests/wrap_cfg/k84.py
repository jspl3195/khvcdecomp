NOBJ = 6
NATSZ = 0x400
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
SCR = 0x400 + NOBJ * NATSZ + 0xc00
def vt(j): return (1, SCR + 0x1000 + 0x400 * j)
SZ = [0x14, 0, 0x10, 0x30, 0xfffffffc, 0xfffffff0, 0x200]
FUNCS = [('AEEStaticMod_New', 0x00101A18, [SZ, [0, at(1), at(1), at(1)], [0x1234], [0, at(2), at(2), at(2)],
                                          [0, 0x5555], [0, 0x6666]]),
         ('AEEMod_Load', 0x00100000, [[0, at(1)], [0x1234], [0, at(2)]]),
         ('AEEApplet_New', 0x00101760, [[0xe0, 0, 0x1c, 0x20, 0xffffffff, 0xffff8000], [0x01026191], [0, at(1), at(1), at(1)],
                                        [0, at(4), at(4), at(4)], [0, at(2), at(2), at(2)], [0x7777], [0, 0x8888]]),
         ('AEEMod_CreateInstance', 0x00101998, [[at(5)], [at(1), 0], [0x01026191, 7], [at(2), 0x4444]])]
CHOICEN = {1: {0: [vt(0)]}, 4: {0: [vt(1)]}, 5: {0xc: [0, (3, 0x200)]}, 2: {0: [0x2222]}}
VTABLES = {'a_shell': {0: 1, 8: 3}, 'b_mod': {0: 1}, 'c_fn': {0: 4}, 'help': {0x68: 1, 0x6c: 1}}
HELPER = 'help'
VRET = {('help', 0x68): [0, at(3, 0x80), at(3, 0x80)], ('c_fn', 0): [0, 5, 0xffffffff]}
VWRITE = {('a_shell', 8): [(2, (0,), [0, 0x9999, 0x9999])]}
DATAPTR = {'AEEMod_AddRef': 0x00101984, 'AEEMod_Release': 0x001019CC, 'AEEMod_CreateInstance': 0x00101998,
           'AEEMod_FreeResources': 0x001019C8, 'AEEApplet_AddRef': 0x00101744, 'AEEApplet_Release': 0x00101898,
           'AEEApplet_HandleEvent': 0x00101758}
RIRAND = 1
