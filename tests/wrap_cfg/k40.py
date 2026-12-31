NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
F = [0x3f000000, 0xbf000000, 0x3dcccccd, 0, 0x3c000000, 0xbc000000, 0x7fc00000, 0x40400000, 0x80000000, 0xbe800000, 0x3e800000, 0x3f800000]
FUNCS = [('character_fit_move', 0x00110190, [[at(0)], [at(2)], [0, at(2, 0x40)]])]
CHOICEN = {0: {0x84: [at(1)], 0x1c8: [0, 1, 2, 3, 3, 0xc, 0xd, 0xe, 0x10, 5], 0x1cc: [10, 10, 0xb, 0xb, 8, 9],
               0x274: [0, 1], 0x29c: [0, 1, 0], 0x288: F, 0x294: F, 0x68: F, 0x6c: F, 0x70: F},
           2: {0: F, 4: F[3:] + F[:3], 8: F[5:] + F[:5]}}
STUBRET = {'float_add': F, 'float_subtract': F[1:] + F[:1], 'float_multiply': F[2:] + F[:2],
           'float_reverse_subtract': F[4:] + F[:4], 'game_get_surface_height': F[6:] + F[:6],
           'level_object_get_height': F, 'int_to_float': F}
STUBWRITE = {'game_get_surface_height': [(5, [0, 1, 1])]}
DUMPARGS = {'motion_entity_rotate_by_heading': {1: [0xffffffff] * 3}}
RIRAND = 1
