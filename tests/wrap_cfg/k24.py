NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FL = [0, 0x3f800000, 0xc0000000, 0x40a00000, 0x80000000, 0x41000000, 0x3f000000]
FL2 = [0x3e800000, 0x40400000, 0xbf800000, 0x3f800000]
D = [0x3ff0000000000000, 0xbfe0000000000000, 0x4000000000000000, 0]
T = [0, 100, 199, 200, 201, 800, 1000]
FUNCS = [('enemy_lunge', 0x0011abc4, [[at(0)], T])]
CHOICEN = {0: {0x148: [0x65, 0x66, 0xcd, 0, 0x65, 0x66, 0xcd], 0x15c: T, 0x20: [at(1)], 0x4c: [-1, 3, 7],
               0x190: FL, 0x194: FL2, 0x198: FL, 0xb4: FL2, 0xb8: FL}}
STUBWRITE = {'enemy_get_player_point': [(0, FL, 0), (0, FL2, 4)],
             'level_object_get_position': [(0, FL, 0), (0, FL2, 4), (0, FL, 8)]}
STUBRET = {'motion_entity_get_heading': FL, 'float_add': FL + FL2, 'float_to_double': D, 'double_multiply': D,
           'math_cos': D, 'math_sin': D[::-1], 'double_divide': D, 'double_to_float': FL2 + FL,
           'float_reverse_subtract': FL, 'float_multiply': FL2 + FL, 'float_subtract': FL, 'int_to_float': FL,
           'float_compare_less': FL, 'level_object_set_position': [0, 1]}
RIRAND = 1
