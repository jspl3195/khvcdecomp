NOBJ = 10
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
KF, SW, TRK = (1, VTB + 0x400), (1, VTB + 0x800), (1, VTB + 0xc00)   # help, kf, sw, trk
FUNCS = [('game_create_objects', 0x00121134, [[at(0)], [at(4)], [0, at(3)]]),
         ('animations_add_from_scene', 0x0012088c, [[at(9)], [0, at(4)]])]
VTABLES = {'sw': {4: 1, 8: 3, 0xc: 2, 0x14: 2, 0x18: 3, 0xac: 2, 0xb0: 3, 0xd0: 2},
           'trk': {4: 1, 0x4c: 2, 0x54: 2}, 'kf': {4: 1, 0x4c: 2}}
CHOICEN = {0: {0x214: [at(1)]}, 1: {0x94: [at(2)]}, 4: {0: [SW]}, 5: {0: [SW]}, 6: {0: [TRK]}, 7: {0: [SW]},
           8: {0: [KF]}, 9: {0x10: [5, -1, 7], 0x14: [7, -1], 0x18: [9, 5, -1], 0x1a0: [0, 100], 0x1a4: [200, 0],
                             0x1a8: [6000, 50], 0x330: [0, 0x12345678], 0x394: [0, 0x87654321], 0x390: [0, 0x11223344], 0x3f4: [0, 0x55667788]}}
VRET = {('sw', 8): [1, 0, 1, 1, 0, 1, 1, 1, 0, 1], ('sw', 0xb0): [0, 0, 1, 0, 5], ('sw', 0x18): [0, 1, 0, 0],
        ('trk', 0x4c): [0, 1, 0], ('trk', 0x54): [0, 0, 1]}
VWRITE = {('sw', 0xac): (1, (0,), [0, 1, 2, 0, 1, 0]), ('sw', 0xb0): (2, (0,), [at(5)]),
          ('sw', 8): (2, (0,), [at(5), at(4)]), ('sw', 0xd0): (1, (0,), [at(7)]),
          ('sw', 0x14): (1, (0,), [0, 1, 2, 0]), ('sw', 0x18): (2, (0,), [at(6)]),
          ('trk', 0x4c): (1, (0,), [at(7)]), ('trk', 0x54): (1, (0,), [at(8)]),
          ('sw', 0xc): (1, (0,), [0, 5, 7, 9, 11]), ('kf', 0x4c): (1, (0,), [0, 100, 5000, 50])}
STUBWRITE = {'user_parameter_get_text_2': [(3, [0, at(2, 0x300), at(2, 0x300)], 0)]}
STUBRET = {'game_find_free_object_slot': [-1, 0, 5, 119], 'node_has_tag': [0, 1, 0, 0, 0],
           'motion_entity_create': [at(3)], 'combat_region_create': [at(3)], 'boss_combat_region_create': [at(3)],
           'level_object_create': [at(3)], 'animations_find_free_slot': [-1, 0, 2, 98]}
RIRAND = 1
VTABLES['help'] = {0x6c: 1}
HELPER = 'help'
DATAPTR = {'STRING_MOTIONENTITY': 0x00127788, 'STRING_COMBATREGION': 0x00127798, 'STRING_BOSSCOMBATREGION': 0x001277A8,
           'STRING_NOPARENT': 0x001277BC, 'STRING_DEADEND': 0x001277C8}
for o_ in range(0x330, 0x3f8, 4):
    CHOICEN[9][o_] = [0, 0x12345678, 0x01020304]
