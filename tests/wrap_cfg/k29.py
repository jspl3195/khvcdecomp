NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FL = [0, 0x3f800000, 0xc0000000, 0x40a00000, 0x80000000, 0x41200000, 0x3d000000, 0x43400000, 0x42000000]
FL2 = [0x3e800000, 0x41100000, 0xbf800000, 0x43300000, 0x3dcccccd, 0x43380000]
T = [0, 100, 499, 500, 501, 800, 1000, 2000]
FUNCS = [('enemy_hop_away', 0x0011d6cc, [[at(0)], T])]
CHOICEN = {0: {0x8c: [0x1771, 0x1773, 0, 0x1771, 0x1773], 0x20: [at(1)], 0x74: [at(2)], 0x44: [-1, 3],
               0x270: [0, 1, 0], 0x250: [0, 3, 9], 0x260: T, 0x264: T, 0x268: T,
               0x254: FL, 0x258: FL2, 0x25c: FL, 0x244: FL2, 0x248: FL, 0x24c: FL2},
           2: {0x94: [at(3)]}}
STUBWRITE = {'enemy_get_player_point': [(0, FL, 0), (0, FL2, 4), (0, FL, 8)],
             'level_object_get_position': [(0, FL, 0), (0, FL2, 4), (0, FL, 8)],
             'wrap_angle': [(1, FL2, 0)]}
STUBRET = {'planar_distance_squared_2': FL2 + FL, 'direction_to': FL + FL2, 'motion_entity_get_heading': FL,
           'float_reverse_subtract': FL2, 'float_subtract': FL, 'float_add': FL2 + FL, 'float_to_int': [0, 5, 400, -30, 359],
           'rt_sdiv': [0, 0x0000005a00000001, 0x0000010e00000000, 0xffffffe200000000, 0x000000b400000003],
           'int_to_float': FL2, 'float_sqrt': FL, 'float_multiply': FL2 + FL, 'float_reverse_divide': FL,
           'thunk_level_object_set_position': [0, 1]}
RIRAND = 1
