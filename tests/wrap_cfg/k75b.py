NOBJ = 9
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('character_update', 0x00123588, [[at(0)], [100, 200], [16, 33]])]
D = [0, 0x3f800000, 0xbf800000, 0x80000000, 0x7fc00000, 0x3f000000]
S = [0, 0x3f800000, 0, 0x7fc00000]
B = [0, 1]
C0 = {0x84: [at(1)], 0x150: B, 0x68: S, 0x6c: S, 0x70: S, 0x32c: S, 0x330: S, 0x334: S, 0x284: B,
      0x1cc: [10, 8], 0x1c8: [0, 3, 0xc], 0x1f0: [0, at(6)], 0x1f4: B, 0x1e0: [at(6)], 0x1ec: [at(6)],
      0x24c: [0, at(7)], 0x250: [0, at(8)], 0x254: D, 0x258: D, 0x25c: D, 0x260: D,
      0x264: B, 0x268: B, 0x26c: B, 0x270: B, 0x2a0: [0, 10, 16, 40, 16, 16],
      0x228: [9, 0, 1, 2, 7, 3, 8, 2, 7], 0x230: [0, at(5)], 0x234: [0, at(5)], 0x238: [0, at(5)],
      0x23c: [0, at(4)], 0x240: [0, at(4)], 0x20c: [0, at(5)], 0x210: [0, at(5)], 0x214: [0, at(5)],
      0x218: D, 0x21c: D, 0x220: D, 0x224: B}
CHOICEN = {0: C0, 1: {0x94: [0x9494], 0x9c: [0x9c9c], 0xa8: [at(2)], 0xa4: [at(3)]}, 2: {0x530: [3, 7]},
           5: {0xc: [0x1234]}, 7: {8: [at(6)]}}
VTABLES = {'obj': {0x4c: 2, 0x5c: 2}}
VTFIX = {0: 'obj'}
VDUMP = {('obj', 0x4c): {1: 3}, ('obj', 0x5c): {1: 1}}
STUBRET = {'character_fit_move': [0xffffffff, 8, 10, 0xb], 'character_block_move': [0, 1, 0],
           'int_to_float': D, 'float_subtract': D, 'float_multiply': D, 'float_add': D,
           'motion_entity_get_heading': D, 'game_find_object': [at(7)], 'animations_find': [3, 5],
           'combat_region_hit_enemies': [0, 1, 0], 'boss_combat_region_hit_target': [0, 0, 1]}
STUBWRITE = {'character_fit_move': [(2, D, 0), (1, D, 8)], 'character_move_by_keys': [(1, D, 0), (1, D, 4)],
             'motion_entity_update': [(0, [0, 1], 0x150)],
             'character_update_animations': [(1, S, 0), (1, S, 4)],
             'node_get_world_position': [(0, D, 0), (0, D, 4), (0, D, 8)],
             'level_object_get_position': [(0, D, 0), (0, D, 4), (0, D, 8)]}
RIRAND = 1
DUMPARGS = {n: {1: [0xffffffff] * 3} for n in ('character_fit_move', 'character_block_move', 'character_move_by_keys',
                                              'character_update_animations')}
