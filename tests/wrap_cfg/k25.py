NOBJ = 8
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FL = [0, 0x3f800000, 0xc0000000, 0x40a00000, 0x80000000, 0x41000000, 0x3f000000]
FL2 = [0x3e800000, 0x40400000, 0xbf800000, 0x3f800000]
FUNCS = [('enemy_swap_model', 0x0011f7d4, [[at(0)], [0, 1, 2]]),
         ('game_activate_camera', 0x0011f8ac, [[at(4)]]),
         ('game_set_static_camera', 0x0011ffc0, [[at(4)], [0x1234, 0x0ad65f3d]])]
VTABLES = {'sw': {0xc8: 2, 0x28: 3, 4: 1}}
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
CHOICEN = {0: {0x20: [at(1), at(2), at(3), at(1), at(2)], 0x24: [at(1), at(2)], 0x28: [at(2), at(1)], 0x74: [at(5)]},
           5: {0x94: [at(7)], 0x6c: [at(6)]},
           4: {0x214: [at(5)], 0x1f0: [at(3)], 0: [at(6)]},
           3: {0x1c8: [0, at(7), 5]}, 6: {0: [(1, VTB)]}}
STUBWRITE = {'level_object_get_position': [(0, FL, 0), (0, FL2, 4), (0, FL, 8)],
             'wrap_angle': [(1, FL2, 0)]}
STUBRET = {'motion_entity_get_heading': FL, 'float_reverse_subtract': FL2}
RIRAND = 1
VWRITE = {('sw', 0x28): (2, (0,), [0, at(6), at(6)])}
