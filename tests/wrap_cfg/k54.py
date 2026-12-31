NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
F = [0, 0x80000000, 0x3f800000, 0xbf800000, 0x40a00000, 0x41200000, 0x7fc00000]
FUNCS = [('enemy_close_in', 0x0011c860, [[at(0)], [0, 100, 1000], F]),
         ('enemy_lunge_attack', 0x0011e250, [[at(0)], [0, 100, 1000]]),
         ('enemy_attack', 0x0011e300, [[at(0)], [0, 100, 1000]])]
CHOICEN = {0: {0x9c: [0xfa1, 0xfa1, 0xfa2, 0xfa2, 0xfa2, 0xfa0, 0xfa3], 0xc0: [0, 50], 0x74: [at(1)], 0x20: [at(2)],
               0x28: [at(3)], 0x104: [0, 1, 1, 1, 2, 3, 5, 11, 12, -1], 0x150: [0x65, 0x65, 0xc9, 0xc9, 0x66]},
           1: {0x94: [at(1, 0x100)]}}
STUBRET = {'enemy_end_attack': [0, 1, 7], 'enemy_lunge': [0, 1, 3], 'float_sqrt': F, 'float_multiply': F, 'float_subtract': F}
RIRAND = 1
