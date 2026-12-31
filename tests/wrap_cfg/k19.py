NOBJ = 9
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
O = [(0, 0), at(6, 0x200)]
FUNCS = [('hud_set_cinematic', 0x00109940, [[at(0)], [0, 1, 2]]),
         ('user_parameter_get_int', 0x00114610, [[at(3)], [at(4), 0], [7], [at(5, 0x100)]]),
         ('camera_create', 0x0010b3e8, [O, [at(4), 0], [at(5), 0]]),
         ('character_create', 0x0010b70c, [O, [at(4), 0], [at(5), 0]]),
         ('intro_destroy', 0x0010cd2c, [[at(8)], [0, 1]])]
VTABLES = {'obj': {4: 1}}
VTFIX = {0: 'obj'}
CHOICEN = {0: {0x44: [at(1)]}, 1: {0x70: [at(2)], 0x94: [at(3)], 0x6c: [0, at(4)]},
           2: {0x14: [0x00a000b0, 0x01000080, 0xffff0010]},
           6: {0x200: [0, 5, 0x12345678], 0x478: [0, 0x12345678], 0x47c: [0, 0x12345678]}, 7: {0x200: [0, 5, 0x12345678], 0x478: [0, 0x12345678], 0x47c: [0, 0x12345678]},
           8: {4: [at(1)], 8: [0, at(4)], 0xc: [0, at(4)]}}
RETSK = [(0, 0), at(0), (0, 7)]
RIRAND = 1
STUBRET = {'helper_malloc_2': [0, at(7, 0x200)], 'int_to_double': [0x40000000, 7], 'double_divide': [0x3ff00000, 9],
           'double_to_int': [0x91, 0x7fff, -2], 'float_to_int': [0, 5, -3]}
STUBWRITE = {'user_parameter_get_float': [(3, [0x3f800000, 0x40000000, 0, None], 0)]}
