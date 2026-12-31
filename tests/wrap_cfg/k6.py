NOBJ = 8
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FL = [0, 0x3f800000, 0x40a00000]
FUNCS = [('game_fade', 0x0011295c, [[at(0)], FL, FL, [0xff000000, 0x12345678], [0, 500, -3]])]
VTABLES = {'obj': {4: 1, 0x28: 3, 0xc0: 3, 0x50: 2, 0x5c: 3, 0x8c: 2, 0x84: 2}}
VTFIX = {0: 'obj'}
CHOICEN = {0: {0: [at(1)], 0x22c: [0, at(2)]}}
VWRITE = {('obj', 0x28): (2, (0,), [0] + [at(3)] * 3), ('obj', 0xc0): (2, (0,), [0] + [at(4)] * 4),
          ('obj', 0x50): (1, (0,), [0] + [at(5)] * 6)}
RETSK = [(0, v) for v in FL]
RIRAND = 1
