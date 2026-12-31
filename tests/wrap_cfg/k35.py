NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('motion_entity_move_to', 0x0011316c, [[at(0)], 'i', 'i', 'i', [0, 1, 0, 3], 'i', 'i', 'i',
          [0, 1, 300, -5, 0x7fffffff], 'i', 'i', [0, 1, 0xff, 0x1234], [0, 1, 0xff], [1, 0, 0x2ff], [0, 0x3ecccccd, 0x41000000], [0x3f000000, 0, 0x12345],
          [0, at(2)]])]
CHOICEN = {0: {0x84: [at(1)], 0x5c: [0, 1, 0, 4], 0x198: [0, 0x12345678]}, 1: {0xa4: [at(3)]}}
STUBRET = {'float_add': [0x40a00000, 0x41000000, 5], 'float_divide': [0x3f000000, 9], 'game_get_surface_height': [0x41200000, 7, 0x3f800000]}
STUBWRITE = {'game_get_surface_height': [(5, [0, 1, 1])]}
RIRAND = 1
