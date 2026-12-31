NOBJ = 5
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
SW = (1, VTB + 0x400)
FUNCS = [('level_object_setup', 0x00118910, [[at(0)], [at(3, 0x700)]])]
VTABLES = {'help': {0x10: 2, 0x6c: 1}, 'sw': {0x28: 3}}
HELPER = 'help'
VRET = {('help', 0x10): [0, 1, 2, 0xffffffff, 0]}
CHOICEN = {0: {0x84: [at(1)], 8: [0x0808], 0x14: [0, 0x1414], 0x90: [at(4)], 0x5c: [0, 1]},
           1: {0x94: [0x9494], 0x6c: [at(2)], 0xa4: [0x4444]}, 2: {0: [SW]},
           3: {0x700: [0, 3]}, 4: {0x2c: [0x3f800000, 0x40000000]}}
STUBWRITE = {'user_parameter_get_text_2': [(3, [0, at(3), at(3, 0x100)], 0)]}
STUBRET = {'string_split': [0, 1, 2, 4, 5, 3], 'helper_malloc': [at(3, 0x400)], 'collision_shape_create': [3],
           'game_collect_collision_shapes': [0, 1, 2, 0xffffffff], 'string_hash': [0x1111, 0x2222],
           'string_to_float': [0x3f800000], 'script_parse_lines': [0, 3, 7], 'node_has_tag': [0, 1, 0]}
DATAPTR = {'DATA_AT_0012774C': 0x0012774C, 'DATA_AT_00127750': 0x00127750,
           'STRING_CARRIAGE_RETURN_NEWLINE_00127754': 0x00127754, 'STRING_MOVING': 0x00127778,
           'STRING_ALIGN': 0x00127770, 'STRING_NONTERRAIN': 0x00127764, 'STRING_TERRAINONLY': 0x00127758}
RIRAND = 1
