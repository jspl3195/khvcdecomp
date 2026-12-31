NOBJ = 8
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
SW = (1, VTB)
F = [0, 0x3f800000, 0x40000000, 0xbf800000, 0x40a00000, 0x7fc00000]
FUNCS = [('character_set_state', 0x0011f8e0, [[at(0)], [0, 3, 4, 5, 6, 0xc, 0xd, 0xe, 0x11, 0x12, 0x13, 0x14, 0x15]]),
         ('enemy_between_turns', 0x0011daac, [[at(5)], [0, 100, 1000]])]
VTABLES = {'sw': {0x8c: 2}}
CHOICEN = {0: {0x1f0: [0, at(1)], 0x1f4: [0, 1], 0x1c8: [0, 4, 5, 6, 0xc, 0xe, 0x11, 0x12], 0x1d0: [0, 0xe],
               0x244: [0, at(2)], 0x1e8: [0, at(1, 0x100)], 0x12c: [0, at(3)], 0x84: [at(4)], 0x70: F},
           1: {0: [SW]}, 2: {8: [at(2, 0x100)]}, 4: {0x94: [at(4, 0x100)], 0xa4: [at(4, 0x200)], 0x9c: [at(4, 0x300)],
           0xd4: [at(4, 0x400)], 0x44a: [0x11223344]},
           5: {0x8c: [0x1771, 0x1771, 0x1772, 0x1770, 0x1773], 0x108: [0, 1], 0x74: [at(4)]}}
STUBRET = {'float_add': F, 'float_multiply': F, 'level_object_get_height': F, 'enemy_end_attack': [0, 1, 5],
           'enemy_roam': [0x1234567800000001, 0x12345678, 0]}
STUBWRITE = {'game_extend_bounds': [(2, [0xbf800000, 0x3f800000], 8), (3, [0x40000000, 0x3f800000, 0x7fc00000], 8)],
             'node_get_world_position': [(0, [0x3f000000], 0), (0, [0x3e800000], 4), (0, [0x3e000000, 0x40800000], 8)],
             'level_object_get_position': [(0, [0x3f800000], 0), (0, [0x40000000], 4), (0, [0x40400000], 8)]}
RIRAND = 1
