NOBJ = 6
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('boss_combat_region_place_hitsphere', 0x0011c708, [[at(0)], [at(1)], [-1, -1, 0, 1, 3]])]
CHOICEN = {0: {0x84: [at(2)], 0x118: [at(5)]},
           1: {4: [at(3)]},
           2: {0xa4: [at(4)]},
           3: {0x110: [at(3, 0x400)], 0x400: [0, 0x80000000, 0x3f800000, 0x3dcccccd, 0x7fc00000]},
           4: {0x1f8: [at(4, 0x400)], 0x208: [0, 0x3f800000, 0xc1200000]}}
STUBRET = {'float_add': [0x3f800000, 0x40000000, 0x12345678], 'float_multiply': [0x447a0000, 0x41200000]}
STUBWRITE = {'level_object_get_position': [(0, [0x3f800000, 0x40400000], 0), (0, [0x41000000, 0], 4), (0, [0xc0000000, 0x42c80000, 7], 8)]}
RIRAND = 1
