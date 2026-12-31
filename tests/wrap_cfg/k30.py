NOBJ = 8
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
FL = [0, 0x3f800000, 0xc0000000, 0x40a00000, 0x80000000, 0x41200000, 0x7fc00000]
FL2 = [0x3e800000, 0x41100000, 0xbf800000, 0x43300000, 0xff800000]
FUNCS = [('game_extend_bounds_by_children', 0x00120be8, [[at(0)], [at(4)], [at(2, 0x100)], [at(2, 0x200)], [0, 1]]),
         ('game_extend_bounds', 0x00113474, [[at(0)], [at(4)], [at(2, 0x100)], [at(2, 0x200)], [0, 1]])]
VTABLES = {'sw': {4: 1, 8: 3, 0xac: 2, 0xb0: 3, 0xb8: 2, 0x60: 2, 0x64: 4, 0x38: 5, 0x3c: 3, 0xa0: 4},
           'swerve': {0x10: 3}}
CHOICEN = {0: {0x214: [at(1)], 0: [at(5)]}, 1: {0x94: [at(2)], 0x64: [at(3)]},
           2: {0x100: FL, 0x104: FL2, 0x108: FL, 0x200: FL2, 0x204: FL, 0x208: FL2},
           3: {0: [(1, VTB + 0x400)]}, 4: {0: [(1, VTB)]}, 6: {0: [(1, VTB)]}, 7: {0: [(1, VTB)]},
           5: {0: [(1, VTB)], 0x100: FL, 0x104: FL2, 0x108: FL, 0x110: FL2, 0x114: FL, 0x118: FL2}}
VRET = {('sw', 8): [1, 0, 1, 0, 1, 1, 0, 1, 1, 0, 0, 1], ('swerve', 0x10): [0, 1, 0]}
VWRITE = {('sw', 0xac): (1, (0,), [0, 1, 2, 0, 0, 0, 3]), ('sw', 0xb0): (2, (0,), [at(6)]),
          ('sw', 8): (2, (0,), [at(6), at(7)]), ('sw', 0xb8): (1, (0,), [at(7)]),
          ('sw', 0x60): (1, (0,), [0, 1, 2, 3]),
          ('sw', 0x64): [(2, (0,), FL), (2, (4,), FL2), (2, (8,), FL), (2, (12,), FL2), (3, (0,), [at(7)])],
          ('sw', 0x3c): [(2, (0,), FL2), (2, (4,), FL), (2, (8,), FL2)],
          ('swerve', 0x10): (2, (0,), [at(7)])}
STUBRET = {'node_has_tag': [0, 0, 0, 1], 'helper_malloc': [at(5, 0x100)], 'float_multiply': FL + FL2, 'float_add': FL2 + FL}
STUBWRITE = {'node_get_world_position': [(0, FL, 0), (0, FL2, 4), (0, FL, 8)]}
DATAPTR = {'STRING_DEADEND': 0x001277C8}
RIRAND = 1
VDUMP = {('sw', 0x3c): {2: 4}}
