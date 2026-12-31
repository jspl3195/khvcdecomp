NOBJ = 9
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * 0x800 + 0xc00 + 0x1000
FL = [0, 0x3f800000, 0xc0000000]
FUNCS = [('animations_set_position', 0x0011fcc4, [[at(0)], [0, 1, 99], [-1, 0, 5, 300]]),
         ('thunk_level_object_set_position', 0x0011fd8c, [[at(1)], FL, FL, FL]),
         ('level_object_set_position', 0x0011fd90, [[at(1)], FL, FL, FL]),
         ('motion_entity_set_pitch', 0x00120244, [[at(1)], FL]),
         ('motion_entity_set_heading', 0x00120290, [[at(7)], FL]),
         ('app_pause', 0x0012056c, [[at(2)], [0, 1]])]
VTABLES = {'obj': {0x28: 3, 0x4c: 2, 0x5c: 3, 0x60: 3, 0x64: 3}, 'shell': {0x30: 3}, 'tf': {0x5c: 2}}
VTFIX = {0: 'obj'}
CHOICEN = {0: {4: [at(3)], 0xc: [0, 100, -5], 0x718: [at(4)]}, 1: {8: [0, at(3), at(3)], 0x84: [at(5)], 0x158: [0, at(8)]},
           7: {8: [at(8)], 0x84: [at(5)]}, 2: {0xc: [at(6)]}, 6: {0: [(1, VTB + 0x400)]}, 8: {0: [(1, VTB + 0x800)]}, 4: {0: [0, at(3)], 4: [0, at(3)], 0x18c: [0, at(3)]}}
VWRITE = {('obj', 0x28): (2, (0,), [0, at(3), at(3)])}
RETSK = [(0, v) for v in FL]
RIRAND = 1
