NOBJ = 6
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
F = [0, 0x3f800000, 0x40000000, 0xbf800000, 0x3f000000, 0x7fc00000, 0x80000000]
FUNCS = [('character_take_hit', 0x0011498c, [[at(0)], F]),
         ('enemy_hit_player_if_near', 0x00114a1c, [[at(1)], F])]
CHOICEN = {0: {0x84: [at(2)], 0x310: [0, 3, 0x1234]},
           1: {0xc: F, 0x4: [0x11111111], 0x8: [0x22222222], 0x24: [0x3333], 0x40: [at(4)], 0x74: [at(2)]},
           2: {0xa8: [at(3)], 0xbc: [0, 0x5555], 0xa4: [at(5)]},
           3: {0x594: [0, 1, -1, 100], 0x534: [1, 2, 7]},
           4: {0x11c: F}, 5: {0x1f8: [at(0)]}}
STUBRET = {'planar_distance_squared_2': F, 'int_to_float': F, 'float_reverse_divide': F}
STUBWRITE = {'level_object_get_position': [(0, [0x3f800000, 7], 0), (0, [0x40000000], 4), (0, [0x40400000, 9], 8)]}
RIRAND = 1
