NOBJ = 8
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('hitsphere_update', 0x00121C6C, [[at(0)], [1000], [0, 33, 5000]])]
VTABLES = {'help': {0xac: 0}}
HELPER = 'help'
VRET = {('help', 0xac): [500, 2000, 9000]}
D = [0, 0x80000000, 0x3f800000, 0x42b40000]
A = [-1, 3, 5, 7, 9]
CHOICEN = {0: {0x48: [0, 0, 0, 1], 0x44: list(range(12)) + [0xffffffff], 4: [at(1)], 0x20: [at(3)], 0x24: [at(4)],
               0x80: [0, 1], 0x84: [0, 100], 0x88: [0, 100, -5, 50], 0x8c: [0, 2], 0x90: [0, 1, 2], 0x94: [0, 300, -1],
               0x98: [0, 33, 34, 5000], 0x9c: [-1, 0, 1000], 0xa0: [-1, 0, 400, 1000, 1500], 0xa4: [0, 1, 2, 0xffffffff],
               0xb0: [0, 1], 0xb4: [0, 10, 33, 5000, -3], 0x4c: [-1, 3, 5, 5, 9], 0x58: [5], 0x5c: A, 0x60: A, 0x64: A,
               0x78: [-1, -1, 7], 0x7c: A, 0x28: D, 0x2c: D, 0x30: D, 0x34: D, 0x38: D},
           1: {0x110: [at(2)], 0x118: [0x3c23d70a], 0x140: D, 0x150: [0, 1], 0x154: [0, 1], 0xc: [0xc0c0]},
           2: {0: D},
           3: {0x94: [0x9494], 0x9c: [0x9c9c]},
           4: {0x118: [at(5)]}, 5: {0: [at(6)], 4: [at(7)]},
           6: {0x140: D, 8: [0x0808], 0xc: [0x0c06]}, 7: {0x140: D, 8: [0x0807], 0xc: [0x0c07]}}
STUBRET = {'animations_get_state': [4, 1, 4], 'level_object_is_visible': [0, 1, 1], 'direction_to': D,
           'float_subtract': D, 'boss_combat_region_pick_marker': [0, 1], 'node_has_tag': [0, 1],
           'animations_get_duration': [700]}
STUBWRITE = {'level_object_get_position': [(0, D, 0), (0, D, 4)], 'wrap_angle': [(1, [0x41200000, None], 0)],
             'hitsphere_play_animation': [(0, [None, None, 0xffffffff, 3], 0x4c)]}
RIRAND = 1
DATAPTR = {'STRING_PLAYARRIVEANIM': 0x00126E98}
