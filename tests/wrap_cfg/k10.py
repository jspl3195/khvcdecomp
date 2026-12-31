NOBJ = 8
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FL = [0, 0x3f800000, 0x40000000, 0xc0a00000, 0x41200000]
FL2 = [0x40400000, 0xbf800000, 0x3f000000]
E = [at(0)]
FUNCS = [('motion_entity_translate_by', 0x0011ca8c, [E, FL, FL2, FL, [0, 1]]),
         ('motion_entity_move_by', 0x0011ca70, [E, FL, FL2, FL, [0, 1]]),
         ('character_get_root_offset', 0x0011de04, [E, [at(6, 0x100)]]),
         ('motion_entity_pitch_by', 0x0011e36c, [E, FL]),
         ('motion_entity_turn', 0x0011e3c0, [E, FL])]
VTABLES = {'obj': {0x48: 2, 0x4c: 2, 0x5c: 2}}
VTFIX = {0: 'obj'}
CHOICEN = {0: {8: [at(1)], 0x84: [at(2)], 0x128: [0, at(3)], 0x158: [0, at(1)], 0x1dc: [at(1)]}}
for o in (0x68, 0x6c, 0x70, 0x130, 0x140, 0x1f8, 0x1fc, 0x200):
    CHOICEN[0][o] = FL
VWRITE = {('obj', 0x48): [(1, (0,), FL), (1, (4,), FL2), (1, (8,), FL)]}
VDUMP = {('obj', 0x4c): {1: 3}, ('obj', 0x5c): {1: 1}}
STUBWRITE = {'motion_entity_rotate_by_heading': [(1, FL2, 0), (1, FL, 4), (1, FL2, 8)], 'level_object_get_position': [(0, FL, 0), (0, FL2, 4), (0, FL, 8)]}
RETSK = [(0, v) for v in FL + FL2]
RIRAND = 1
DUMPARGS = {'motion_entity_rotate_by_heading': {1: [0xffffffff] * 3}}
