NOBJ = 8
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
FUNCS = [('character_attack', 0x0010db04, [[at(0)], [7, 7, 7, 0, 1, 2, 3, 0]])]
VTABLES = {'sw': {0x8c: 2}}
CHOICEN = {0: {0x1c8: [0, 1, 0xc, 0xe, 0xd, 3, 0], 0x20c: [0, at(1)], 0x84: [at(2)], 0x1cc: [10, 10, 3],
               0x1f0: [at(3)], 0x88: [0, 1, 2, 7, 45, 1000]},
           2: {0xa8: [at(4)], 0xbc: [0, at(5), at(5)]}, 3: {0: [(1, VTB)]},
           4: {0x594: [0, 40, 40], 0x524: [0, 1, 3, 1]}}
STUBRET = {'game_find_object': [0, at(6), at(6, 0x100)], 'float_to_double': [0x3ff0000000000000, 0x3fe0000000000000, 0x4000000000000000, 0x3ff8000000000000, 0x4008000000000000, 0x7ff8000000000000, 0x3ff0000000000001]}
RIRAND = 1
DATAPTR = {'STRING_OUT_OF_MAGIC_00126FBC': 0x00126FBC}
