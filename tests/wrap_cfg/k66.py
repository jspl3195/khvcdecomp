NOBJ = 5
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
SW = (1, VTB + 0x400)
F = [0, 0x3f800000, 0x40000000]
FUNCS = [('motion_entity_setup', 0x001180c4, [[at(0)], [at(3, 0x700)]])]
VTABLES = {'help': {0x6c: 1}, 'sw': {4: 1, 8: 3, 0x48: 2, 0x5c: 2, 0xb0: 3}}
HELPER = 'help'
VWRITE = {('sw', 0xb0): (2, (0,), [0, at(2)])}
CHOICEN = {0: {0x84: [at(1)], 8: [at(2, 0x100)], 0x158: [0, at(2, 0x200)], 0x120: F, 0x124: F},
           1: {0x94: [at(1, 0x400)]}, 2: {0: [SW], 0x100: [SW], 0x200: [SW]}, 3: {0x700: [0]}}
STUBWRITE = {'user_parameter_get_text_2': [(3, [0, at(3), at(3, 0x100)], 0)],
             'user_parameter_get_float': [(3, [0x40000000, None, 0x3f800000], 0)]}
STUBRET = {'string_split': [0, 1, 2, 3, 0xffffffff], 'helper_malloc': [at(4), at(4, 0x100), at(4, 0x200)],
           'string_to_float': F, 'float_divide': [0x3a83126f, 0, 0x3f800000]}
DATAPTR = {'STRING_CARRIAGE_RETURN_NEWLINE_001270F8': 0x001270F8}
RIRAND = 1
