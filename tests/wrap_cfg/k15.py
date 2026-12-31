NOBJ = 10
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FUNCS = [('game_start_sequence', 0x0010ed54, [[at(0)], [at(5), 0], [3, 0x1234]]),
         ('app_context_bind_screen', 0x001132a8, [[at(2)]]),
         ('user_parameter_get_float', 0x001145b4, [[at(2)], [at(5), 0], [7], [at(9, 0x100)]]),
         ('node_has_tag', 0x00119b0c, [[at(2)], [at(5), 0], [at(8)]])]
VTABLES = {'g3d': {0x20: 9}, 'help': {0x10: 2, 0x6c: 1}}
HELPER = 'help'
VTFIX = {0: 'g3d'}
CHOICEN = {0: {0x214: [at(1)], 0x218: [0, at(9)], 0x21c: [0, at(9)], 0x220: [0, at(9)], 0x224: [0, at(9)], 0x228: [0, at(9)]},
           1: {0x94: [at(2)], 0x68: [at(3)], 0x70: [at(4)], 0x74: [0, 5, 0xfff00010], 0x78: [0xa000b0, 0x100010, 0xff80ffc0]},
           2: {0xc: [at(1)]},
           4: {8: [at(6)], 0x14: [0x12345678, 0x00800100], 0x18: [0x10, 0xffff8000]},
           7: {0: [at(8), 0], 4: [at(6), 0], 8: [at(8), 0], 12: [at(6), 0]}}
RETSK = [(0, 0), at(0), (0, 7)]
RIRAND = 1
VRET = {('help', 0x10): [0, 1, 1, 5, 1], ('g3d', 0x20): [0, 3, -1]}
STUBRET = {'script_sequence_create': [at(9), 0], 'helper_malloc': [at(7)], 'string_split': [0, 1, 2, 3, 4],
           'string_to_float': [0x3f800000, 7], 'int_to_float': [0x43200000, 0x42f00000, 1],
           'float_reverse_divide': [0x3faaaaab, 9], 'user_parameter_get_text_2': [0, 1, 5]}
STUBWRITE = {'user_parameter_get_text_2': [(3, [0, at(6), at(6)], 0)]}
DATAPTR = {'STRING_CARRIAGE_RETURN_NEWLINE_00127F08': 0x00127F08}
