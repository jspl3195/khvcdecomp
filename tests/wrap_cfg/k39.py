NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
F = [0x3f000000, 0xbf000000, 0x3dcccccd, 0, 0x3c000000, 0xbc000000, 0x7fc00000, 0x40400000, 0x80000000, 0xbe800000, 0x3e800000]
D = [0, at(0), at(2)]
FUNCS = [('item_drops_spawn', 0x0010fbf4, [[at(0)], 'i', 'i', 'i', 'i', [0, -1, 1, 5], [1, 0, -3], 'i',
          [0x3dcccccd, 0x3e800000, 0], 'i']),
         ('item_drops_spawn_around', 0x0010fb90, [[at(0)], 'i', 'i', 'i'])]
VTABLES = {'help': {0x6c: 1}}
HELPER = 'help'
O = {0: [at(1)], 0x2c: [0x12345678, 0x00345678], 0x30: [0x12345678, 0x00345678], 0x34: [0x12345678, 0x00340078]}
for k in range(10):
    O[4 + 4 * k] = [0, at(2, 0x80 * k), at(2, 0x80 * k)]
C3 = {}
for k in range(15):
    C3[4 * k] = F[k % len(F):] + F[:k % len(F)]
CHOICEN = {0: O, 3: C3}
STUBRET = {'item_drops_find_free_slot': [-1, 0, 3, 9, 2], 'random_floats': [at(3)],
           'float_multiply': F, 'float_add': F[3:] + [0x3f800000], 'float_to_int': [0, 7, 100],
           'game_get_surface_height': [0x41000000, 0x3f800000]}
STUBWRITE = {'item_drops_get_chances': [(1, [0x3e800000, 0x3f000000, 0], 0), (1, [0x3f400000, 0x3e000000], 4)],
             'game_get_surface_height': [(5, [0, 1, 1])]}
RIRAND = 1
DUMPARGS = {'motion_entity_rotate_by_heading': {1: [0xffffffff] * 3}}
