NOBJ = 3
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
NOW = [1000, 1499, 1500, 1501, 2000, 900]
FUNCS = [('enemy_leap_attack', 0x0010D56C, [[at(0)], NOW]),
         ('enemy_swing_attack', 0x0010D7C4, [[at(0)], NOW]),
         ('enemy_near_attack', 0x0010D95C, [[at(0)], NOW])]
CHOICEN = {0: {0x104: [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0xffffffff],
               0x140: [0x65, 0x66, 0xcc, 0xce, 0xcd, 0],
               0x144: [0x65, 0x66, 0xcd, 0xce, 0xcc, 0],
               0x168: [1000, 1500, 2000, 0, 3000], 0x16c: [1000, 1500, 2000, 2500, 2501, 1999, 0],
               0x74: [at(1)], 0x20: [0x2020], 0x2c: [0x2c2c]},
           1: {0x94: [0x9494], 0x9c: [0x9c9c]}}
STUBWRITE = {'level_object_get_position': [(0, [0x3f800000, 0x40000000], 0), (0, [0x40400000, 0xbf800000], 4),
                                            (0, [0x40800000], 8)],
             'enemy_get_player_point': [(0, [0x41000000, 0], 0), (0, [0x41100000], 4), (0, [0x41200000], 8)],
             'wrap_angle': [(1, [0x3f000000, None], 0)]}
STUBRET = {'enemy_attack_step': [0, 1], 'animations_get_duration': [700, 1500],
           'float_compare_greater': [0x20000000, 0x60000000, 0x80000000],
           'direction_to': [0x42b40000], 'motion_entity_get_heading': [0x43000000],
           'enemy_swing_attack': [0, 1, 7]}
RIRAND = 1
