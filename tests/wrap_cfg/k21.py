NOBJ = 6
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FL = [0, 0x3f800000, 0xc0000000, 0x80000000]
FUNCS = [('camera_set_focus', 0x0011f394, [[at(0)], [at(2), at(3)], [0, 1, 7], [0x42b40000, 0], [0, 1, 1]])]
VTABLES = {'obj': {0x4c: 2, 0x58: 2, 0x5c: 2, 0xb0: 3}}
VTFIX = {0: 'obj'}
CHOICEN = {0: {8: [at(1)]}, 2: {0: [2, 1, 0x102, 0x12345602], 8: [at(1), at(4)]}, 3: {0: [2, 3], 8: [at(4)]}}
RETSK = [(0, 0), at(0), (0, 7)]
RIRAND = 1
VWRITE = {('obj', 0x58): [(1, (0,), [0x42b40000, 0, 0xc2b40000]), (1, (4,), FL), (1, (8,), FL), (1, (12,), [0, 0xbf800000, 0x3f800000, 0x80000000, None])],
          ('obj', 0xb0): (2, (0,), [0, at(5), None])}
STUBRET = {'level_object_get_height': [0x40000000, 0], 'float_multiply': [0x3f800000, 7], 'float_add': [0x41000000, 3],
           'float_to_double': [0, 0xbff0000000000000, 0x3ff0000000000000, 0x8000000000000000]}
STUBWRITE = {'level_object_get_position': [(0, FL, 0), (0, FL, 4), (0, [0x40400000, 0, 9], 8)]}
VDUMP = {('obj', 0x5c): {1: 4}}
