NOBJ = 14
NATSZ = 0x400
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FUNCS = [('game_update_objects', 0x00122450, [[at(0)], [100, 200], [16, 33]])]
D = [0, 0x3f800000, 0xbf800000, 0x80000000, 0x7fc00000, 0x3f000000]
B = [0, 1]
G = {0x20c: [0, 1, 0], 0x1f8: [at(2)], 0x1f0: [at(3)], 0x210: D, 0x214: [at(1)], 0x22c: [0],
     0x230: [0, 10, 16, 40, 16], 0x234: [0x3f800000, 0x7fc00000], 0x238: D}
for j in range(5): G[0x218 + 4 * j] = [0, at(10)]
for j in range(120): G[0x10 + 4 * j] = [0, at(4 + j % 6)] if j < 12 or j > 115 else [0]
O = {0: [0, 1, 4, 5, 2], 0x3c: B, 0x54: B}
CHOICEN = {0: G, 1: {0x6c: [at(11)], 0x94: [0x9494]}, 2: {0x12c: [0, 0, at(4)], 0x3c: B, 0x80: D, 0x140: D},
           3: {0x3c: B}}
for k in range(4, 10): CHOICEN[k] = O
VTABLES = {'obj': {4: 1, 0x4c: 2, 0x84: 2, 0x8c: 2, 0xc4: 2}}
VTFIX = {0: 'obj'}
VWRITE = {('obj', 0xc4): [(1, (0,), [0, at(12), at(12)])]}
VDUMP = {('obj', 0x4c): {1: 3}}
STUBRET = {'script_sequence_update': [0, 1, 0], 'level_object_get_height': D,
           'float_to_double': [0x3ff0000000000000, 0xbff0000000000000, 0, 0x8000000000000000, 0x7ff8000000000000],
           'int_to_float': D, 'float_multiply': D, 'float_add': D}
STUBWRITE = {'node_get_world_position': [(0, D, 0), (0, D, 4), (0, D, 8)],
             'level_object_get_position': [(0, D, 0), (0, D, 4), (0, D, 8)]}
HOSTPRE = 'float64 ZERO_DOUBLE = { 0, 0 };\n'
RIRAND = 1
