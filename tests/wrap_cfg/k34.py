NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
FUNCS = [('level_object_destroy', 0x0010cab0, [[at(0)], [0, 1]])]
VTABLES = {'help': {0x6c: 1}, 'sw': {4: 1}}
HELPER = 'help'
O = {0x10: [0, at(1)], 0x1c: [0, 1, 7], 0x18: [0, at(2)], 0x14: [0, at(2, 0x100)], 8: [at(1, 0x40), 0],
     0xe0: [0, 1, 3], 0x90: [0, at(2, 0x300)], 0x94: [at(2, 0x340), 0], 0x98: [0, at(2, 0x380), 5],
     0xec: [0, 1, 2], 0xe4: [at(2, 0x400), 0], 0xe8: [0, 0, at(2, 0x440)]}
for k in range(4):
    O[0xf0 + 4 * k] = [0, at(3, 0x100 * k), at(3, 0x100 * k)]
    O[0x100 + 4 * k] = [0, 1, 3, 2, 0][k:] + [1, 3][:k]
CHOICEN = {0: O, 1: {0: [(1, VTB + 0x400)], 0x40: [(1, VTB + 0x400)]},
           3: dict(((0x100 * k + 4 * j), [0, at(2, 0x500 + 0x40 * k + 4 * j), at(2, 0x600)][j % 3:] + [0, at(2, 0x700)])
                   for k in range(4) for j in range(3))}
RIRAND = 1
