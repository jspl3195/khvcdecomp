NOBJ = 8
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
FUNCS = [('level_object_update', 0x0012407c, [[at(0)], 'i', 'i'])]
VTABLES = {'sw': {4: 1, 0xa8: 2, 0xc4: 2}}
CHOICEN = {0: {0x40: [0, 1, 1], 0x44: [0, 1], 0x18: [0, at(1)], 8: [at(2)], 0x84: [at(3)], 0xe0: [0, 1, 2],
               0x90: [at(7)], 0x94: [at(7, 0x100)], 0xec: [0, 1, 2], 0xe4: [at(7, 0x200)], 0xe8: [at(7, 0x300)]},
           2: {0: [(1, VTB)]}, 5: {0: [(1, VTB)]}, 6: {0: [(1, VTB)]},
           3: {0x94: [at(4)], 0x6c: [at(5)]},
           7: {4: [8, 3], 0x104: [3, 8], 0x204: [8, 5], 0x304: [7, 8]}}
VWRITE = {('sw', 0xc4): (1, (0,), [0, at(6), at(6)])}
STUBWRITE = {'node_get_world_position': [(0, [0, 0x3f800000, 5], 0), (0, [7, 0x40000000], 4), (0, [9, 1], 8)]}
RIRAND = 1
