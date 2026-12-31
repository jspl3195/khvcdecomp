NOBJ = 8
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FL = [0, 0x3f800000, 0x40000000, 0x40a00000, 0xbf800000, 0x41200000]
FUNCS = [('camera_avoid_walls', 0x0010e280, [[at(0)], [at(5, 0x100)], [at(6, 0x100)]]),
         ('animations_drop_missing', 0x0010e94c, [[at(7)]]),
         ('animations_release_controllers', 0x0010e9bc, [[at(7)]]),
         ('level_object_is_visible', 0x00114750, [[at(0)]])]
VTABLES = {'obj': {4: 1, 0xc: 2, 0x28: 3, 0x88: 2, 0xbc: 6}}
VTFIX = {0: 'obj'}
CHOICEN = {0: {0x84: [at(1)], 0x204: [0, at(3)], 0x1cc: [at(4)], 0x8: [at(3)]},
           1: {0xa4: [at(2)], 0x6c: [0, at(3)]},
           2: {0: [at(3)]},
           4: {0x68: FL, 0x6c: FL},
           5: {0x100: FL, 0x104: FL, 0x108: FL},
           6: {0x100: FL, 0x104: FL, 0x108: FL},
           7: {0: [at(1)], 0x718: [at(4, 0x100)]}}
for i in range(100):
    CHOICEN[7][0x10 + 4 * i] = [-1 & 0xffffffff, 5, 7]
for i in range(100):
    CHOICEN[4][0x100 + 4 * i] = [0, at(3)]
VWRITE = {('obj', 0xbc): (5, (0,), [0, 1, 0x100]), ('obj', 0xc): (1, (0,), FL),
          ('obj', 0x28): (2, (0,), [0, at(3), at(3)]), ('obj', 0x88): (1, (0,), [0, 1, 7])}
RETSK = [(0, v) for v in FL]
RIRAND = 1
VDUMP = {('obj', 0xbc): {2: 3, 3: 3}}
