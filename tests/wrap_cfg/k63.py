NOBJ = 6
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
F = [0, 0x3f800000, 0xbf800000, 0x3f000000, 0x80000000, 0x7fc00000, 0x40000000]
D = [0x3ff0000000000000, 0x3fe0000000000000, 0x4000000000000000, 0, 0x7ff8000000000000]
FUNCS = [('enemy_hurt_step', 0x0012059c, [[at(0)], [0, 100, 5000, 0x7fffffff]]),
         ('item_drops_update', 0x001226e8, [[at(4)], [0x1234], [0, 16, 200, 6000]])]
CHOICEN = {0: {0x154: [0x65, 0x65, 0x66, 0x67, 0x64], 0x104: [0, 1, 2], 0x134: [0x1340], 0x20: [0x2020], 0x3c: F,
               0x28: [0x2828], 0x24: [0x2424], 0x74: [at(1)], 0x27c: F, 0x6c: [0x6c6c], 0x58: [5], 0x54: [4],
               0x170: [0, 100, 5000]},
           1: {0xa8: [at(2)], 0xbc: [0, 0xbcbc], 0x9c: [0x9c9c], 0xa4: [at(3)]},
           2: {0x594: [0, 1, -1]}, 3: {0x1f8: [0x1f81]},
           4: dict([(0, [at(1)]), (0x60, F)] + [(o, [at(5)]) for o in range(4, 0x2c, 4)] +
                   [(o, [0x00010200, 0x02020101, 0x01000002]) for o in range(0x2c, 0x38, 4)] +
                   [(o, [0, -5, 100, 4000, 6000, 150, 5000, 5016]) for o in range(0x38, 0x60, 4)]),
           5: {0x150: [0, 0, 1]}}
STUBRET = {'float_add': F, 'float_subtract': F, 'float_multiply': F, 'float_to_double': D, 'float_to_int': [0, 1, 3],
           'animations_get_duration': [0, 500], 'enemy_end_attack': [0, 1],
           'rt_sdiv': [0x6400000000, 0x6300000000, 0]}
STUBWRITE = {'level_object_get_position': [(0, [0x3f800000, 7], 0), (0, [0x40000000], 4), (0, [0x40400000, 9], 8)]}
RIRAND = 1
