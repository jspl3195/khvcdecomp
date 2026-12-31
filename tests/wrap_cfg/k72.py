NOBJ = 5
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('character_block_move', 0x0010E448, [[at(0)], [at(4)]])]
D = [0, 0x3f800000, 0xbf800000, 0x40000000, 0x80000000]
CHOICEN = {0: {0x84: [at(1)], 0x1c8: list(range(17)) + [0xc, 0xe, 4, 5, 6], 0x1cc: [0, 8, 11, 10],
               0x68: D, 0x6c: D, 0x70: D, 0x288: D, 0x204: D, 0x208: D, 0x80: D, 0x29c: [0, 0, 1],
               0x298: [0, 0, 1], 0x23c: [0, at(2)], 0x240: [0, at(3)], 0x128: [0x1281], 0x244: [0x2441]},
           1: {0xa4: [0xa4a4]}, 2: {0x110: [0, 1]}, 3: {0x110: [0, 1]}, 4: {0: D, 4: D, 8: D}}
STUBRET = {'game_find_blocking_shape': [0x5ba5e, 0x5ba5e, 0x5ba5f, 0, 0x5ba5e], 'collision_shape_turn_direction': [0, 1, 0xffffffff],
           'float_to_double': [0x3ff0000000000000, 0xbff0000000000000, 0, 0x4000000000000000, 0x3ff0000000000000],
           'level_object_get_height': D, 'float_add': D + [0x3f000000, 0x40400000, 0x7fc00000], 'float_multiply': D, 'float_subtract': D}
RIRAND = 1
HOSTPRE = 'float64 ZERO_DOUBLE = { 0, 0 };\n'
