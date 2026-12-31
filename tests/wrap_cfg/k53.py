NOBJ = 6
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
SW = (1, VTB + 0x400)
F = [0xbf800000, 0xbf800000, 0x40000000, 0, 0x3f800000, 0x7fc00000]
FUNCS = [('collision_shape_setup', 0x00118ed8, [[at(0)], [at(4)], [at(5)]])]
VTABLES = {'help': {0x10: 2, 0x20: 3, 0xf8: 2, 0xfc: 2}, 'sw': {0x28: 3, 0xac: 2}}
HELPER = 'help'
VRET = {('help', 0x10): [0, 1, 1], ('help', 0xf8): [0, 1, 0], ('help', 0xfc): [0, 0, 0, 0, 1, 1, 0]}
VWRITE = {('sw', 0xac): (1, (0,), [0, 1, 3]), ('sw', 0x28): (2, (0,), [0, at(5, 0x100)])}
CHOICEN = {0: {0x34: [at(1)], 0x04: [0, 3, 4, 5, 6, 7, 8, 9]}, 1: {0x94: [at(1, 0x100)], 0xa4: [at(1, 0x200)]},
           4: {0: [SW]}}
STUBRET = {'string_split': [1, 2, 3, 4, 4], 'helper_malloc': [at(2), at(3)], 'string_to_float': F,
           'float_to_double': [0xbff0000000000000, 0x4000000000000000, 0, 0x7ff8000000000000],
           'float_multiply': F + [0x40400000], 'float_subtract': F, 'string_hash': [0x1234], 'node_has_tag': [0, 1]}
DATAPTR = {'DATA_AT_00126FCC': 0x00126FCC, 'STRING_USE_VERTS': 0x00126FD0, 'STRING_OUTER': 0x00126FDC, 'STRING_INNER': 0x00126FE4,
           'STRING_CIRCLE': 0x00126FEC, 'STRING_CYLINDER': 0x00126FF4, 'STRING_CUBOID': 0x00127000, 'STRING_RECT': 0x00127008,
           'STRING_POLY': 0x00127010, 'STRING_SPHERE': 0x00127018, 'STRING_CLOCKWISE': 0x00127020,
           'STRING_PERCENT_DTRANSFORM': 0x0012702C}
STUBWRITE = {'game_extend_bounds': [(2, [0xbf800000, 0x3f800000], 0), (2, [0xc0000000, 0], 4), (2, [0xc0400000, 7], 8),
                                    (3, [0x40000000, 0x3f800000], 0), (3, [0x40400000, 0], 4), (3, [0x40800000, 7], 8)],
             'node_get_world_position': [(0, [0x3f000000], 0), (0, [0x3e800000], 4), (0, [0x3e000000], 8)]}
RIRAND = 1
