NOBJ = 6
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
SW = (1, VTB + 0x400)
FUNCS = [('game_destroy', 0x0010c2c4, [[at(0)], [0, 1]]),
         ('game_clear', 0x0011df14, [[at(0)]])]
VTABLES = {'help': {0x6c: 1}, 'sw': {4: 1}}
HELPER = 'help'
G = {0x214: [at(1)], 0x22c: [0, at(2, 0x100)], 0x1f8: [0, 0x55], 0x1f0: [0, 0x66], 0xc: [0, 0x77], 8: [0, 0x88],
     0: [0, at(2, 0x200)], 4: [0, 0x99], 0x1fc: [0x1234]}
for o in range(0x218, 0x22c, 4): G[o] = [0, 0x44]
for o in range(0x10, 0x1f0, 4): G[o] = [0, 0, at(4), at(5)]
CHOICEN = {0: G, 1: {0xbc: [0, 0x11], 0xc0: [0, 0x22], 0x94: [0x9494], 0x6c: [0, at(2)], 0xa8: [0, at(3)]},
           2: {0: [SW], 0x100: [SW], 0x200: [SW]}, 3: {0x5bc: [0, 0x33]},
           4: {0: [0, 1, 2, 3, 4, 5, 0x104]}, 5: {0: [0, 1, 4, 5, 6]}}
RIRAND = 1
