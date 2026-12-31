NOBJ = 12
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
HS = (1, VTB)
FUNCS = [('boss_combat_region_update', 0x00123D7C, [[at(0)], [1000], [33]])]
VTABLES = {'hs': {0: 1, 4: 3}}
VTREL = ['hs']
D = [0x3f800000, 0x40000000, 0x40400000, 0x40800000, 0x3f000000, 0xbf800000]
CHOICEN = {0: {0x84: [at(1)], 0x130: [0, 1], 0x110: [0, 1, 1], 0x128: [0, 1, 2, 3], 0x120: [at(4)],
               0x11c: [0, at(9), at(10)], 0x114: [0x1414]},
           1: {0xd4: [at(2)], 0xa4: [at(3)], 0x94: [0x9494]}, 2: {0x48: [0x11223344]},
           3: {0x1f8: [at(11)]},
           4: {0: [at(5)], 4: [at(6)], 8: [at(7)]}}
for k, e in ((5, 8), (6, 9), (7, 10)):
    CHOICEN[k] = {0: [HS], 4: [at(e)], 8: D, 0x14: D}
for k in (8, 9, 10):
    CHOICEN[k] = {0x34: [0, 1, 1]}
STUBRET = {'level_object_is_visible': [0, 1, 1], 'vector_length3': D, 'float_to_int': [5, 9]}
STUBWRITE = {'level_object_get_position': [(0, D, 0), (0, D, 4), (0, D, 8)]}
RIRAND = 1
