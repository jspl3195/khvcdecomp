NOBJ = 8
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
K = [0xe035, 0xe036, 0xe037, 0xe031, 0xe032, 0xe022, 0xe010, 0xe033]
FUNCS = [('game_on_key', 0x0011a3ec, [[at(0)], K, 'i']),
         ('camera_on_key', 0x0011a4a0, [[at(6)], K])]
CHOICEN = {0: {0x214: [at(1)], 0x1fc: [0, at(4)], 0x1f8: [at(5)], 0x1f0: [at(6)]},
           1: {0x94: [at(2)], 0xa8: [at(3)]},
           3: {0x5dc: K, 0x5cc: K, 0x5d0: K},
           5: {0x3c: [0, 1]},
           6: {0x3c: [0, 1], 0x84: [at(1)]}}
