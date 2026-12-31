NOBJ = 10
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
SW = (1, VTB + 0x400)
SWV = (1, VTB + 0x800)
HELPER = 'help'
F = [0, 0x3f800000, 0x41200000]
ERR = at(3, 0x500)
FUNCS = [('camera_setup', 0x00117d30, [[at(0)], [ERR]]),
         ('game_update_carried_player', 0x0012171c, [[at(5)], [0, 100, 0x12345], [0, 16, 50]]),
         ('game_add_collision_shapes', 0x00120f8c, [[at(5)], [at(1), at(2)], [at(3)], [at(3, 0x400)], [0, 1, 2, -1]]),
         ('game_collect_collision_shapes', 0x00112cdc, [[at(5)], [at(1), at(2)], [at(3)]]),
         ('game_setup', 0x001150d0, [[at(5)], [ERR]]),
         ('game_setup_objects', 0x00119a28, [[at(5)], [ERR]])]
VTABLES = {'help': {0x6c: 1}, 'sw': {4: 1, 8: 3, 0x30: 5, 0xac: 2, 0xb0: 3}, 'swv': {0x10: 3}}
VRET = {('swv', 0x10): [0, 5, 0], ('sw', 8): [0, 1, 1]}
VWRITE = {('sw', 0x30): (4, (0,), [0, 0, 3, 0xffffffff]), ('sw', 0xac): (1, (0,), [0, 1, 2, 1]),
          ('sw', 0xb0): (2, (0,), [at(2), at(1)]), ('sw', 8): (2, (0,), [at(1), at(2)])}
G = {0x1f0: [at(0)], 0x1f8: [at(4)], 0x214: [at(6)]}
for o in range(0x10, 0x1f0, 4): G[o] = [0, at(8), at(9), at(4)]
CHOICEN = {0: {0x84: [at(6)], 0x158: [0, at(1)], 0x1e0: F, 0x3c: [0, 1], 0x1c8: [0x77]},
           1: {0: [SW]}, 2: {0: [SW]},
           3: {0x400: [0, 1, 5], 0x500: [0, 0, 1]},
           4: {0x12c: [0, 0x1234], 0x3c: [0, 1], 0: [0, 1, 2, 4, 5, 0x105], 0x30: [0, 0, 1]},
           5: G, 6: {0x94: [0x5555], 0x64: [at(7)]}, 7: {0: [SWV]},
           8: {0: [0, 1, 4, 5, 3], 0x30: [0, 0, 1]}, 9: {0: [0, 1, 4, 5, 2], 0x30: [0, 0, 1]}}
E = [(1, [0, 0, 0, 3, 0xffffffff], 0)]
STUBWRITE = {'FUN_00118910': E, 'motion_entity_setup': E, 'combat_region_setup': E, 'boss_combat_region_setup': E,
             'character_setup': E, 'camera_setup': E, 'user_parameter_get_text_2': [(3, [0, 0x1234], 0)]}
STUBRET = {'collision_shape_create': [at(3, 0x600), at(3, 0x640)], 'node_has_tag': [0, 1, 0]}
RIRAND = 1
DATAPTR = {'STRING_DEADEND': 0x001277C8}
