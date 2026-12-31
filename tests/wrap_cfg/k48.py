NOBJ = 6
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('boss_combat_region_throw', 0x00113030, [[at(0)], [at(5)], [0, 0x3f800000], [0x40000000, 0xc0000000], [0x41200000]])]
CHOICEN = {0: {0x11c: [0, at(1)], 0x120: [at(2)], 0x84: [at(3)]}, 2: {4: [at(4)]}, 4: {4: [at(5)]},
           1: {0x110: [at(1, 0x400)], 0x34: [0x12345678]}, 3: {0x94: [at(3, 0x100)]}}
STUBWRITE = {'level_object_get_position': [(0, [0x3f800000, 0x40400000], 0), (0, [0x41000000, 0], 4), (0, [7, 8], 8)]}
RIRAND = 1
