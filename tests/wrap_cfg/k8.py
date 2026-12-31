NOBJ = 8
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FL = [0x3f800000, 0x40000000, 0x40a00000, 0xc0000000, 0x41200000]
D = [0x3f800000, 0xbf800000]
FUNCS = [('game_get_surface_height', 0x00114240, [[at(0)], FL, FL, FL, D, [at(7, 0x100)], [0, 1], FL, [0, 1, 1]])]
VTABLES = {'obj': {4: 1, 0xc: 2, 0x10: 3, 0xbc: 6}}
VTFIX = {0: 'obj'}
CHOICEN = {0: {0: [at(1)], 0x204: [0, 1], 0x208: FL, 0x214: [at(2)]}, 2: {0x64: [at(1)]},
           3: {0x38: [0, 1, 1]}, 4: {0x38: [0, 1, 1]}}
for i in range(120):
    CHOICEN[0][0x10 + 4 * i] = [0, 0, at(3), at(4)]
VWRITE = {('obj', 0x10): (2, (0,), [at(5)]), ('obj', 0xbc): (5, (0,), [0, 1, 0x100]),
          ('obj', 0xc): (1, (0,), FL)}
VRET = {('obj', 0x10): [0, 0, 0, 1]}
STUBWRITE = {'level_object_get_surface': [(3, FL), (4, FL[::-1] + [0x40400000])]}
STUBRET = {'level_object_get_surface': [0, 1, 1]}
RETSK = [(0, v) for v in FL]
RIRAND = 1
VDUMP = {('obj', 0xbc): {2: 3, 3: 3}}
