NOBJ = 8
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FL = [0xbf800000, 0x3f800000, 0x42340000, 0x447a0000, 0xbf800000]
FUNCS = [('item_drops_show_kind', 0x0011f2bc, [[at(0, 0x100)], [at(1)], [0, 1, 2, 3]]),
         ('camera_set_perspective', 0x0011f540, [[at(2)], FL, FL, FL, FL]),
         ('level_object_set_picking', 0x0011fc80, [[at(4)], [0, 1]])]
VTABLES = {'obj': {4: 1, 0x28: 3, 0x54: 2, 0x8c: 2, 0x94: 2, 0xc4: 2, 0xac: 4, 0xbc: 5}}
VTFIX = {0: 'obj'}
CHOICEN = {0: {0x160: FL}, 2: {0xc: [at(3)]}, 3: {0x6c: [0, at(5), at(5)]}, 4: {8: [at(5)], 0x10: [0, at(6)]}}
VWRITE = {('obj', 0x28): (2, (0,), [at(5), at(6), at(7)]), ('obj', 0xc4): (1, (0,), [0, at(6), at(6)]),
          ('obj', 0xac): [(2, (0,), FL[1:]), (2, (4,), FL[2:]), (2, (8,), FL), (2, (12,), FL[::-1])]}
VDUMP = {('obj', 0x54): {1: 3}}
RETSK = [(0, 0), (0, 1)]
RIRAND = 1
