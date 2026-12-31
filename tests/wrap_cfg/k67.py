NOBJ = 5
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
SW = (1, VTB)
FUNCS = [('character_setup', 0x00118318, [[at(0)], [at(4)]])]
VTABLES = {'sw': {0x28: 3, 0x8c: 2, 0x48: 2, 0x94: 2}}
VWRITE = {('sw', 0x28): (2, (0,), [None])}
CHOICEN = {0: {0x84: [at(1)], 8: [0x0808], 0x1dc: [at(3, 0x100)], 0x1e4: [0, at(3, 0x200)], 0x1f4: [0x11223344]},
           1: {0x94: [0x9494], 0x9c: [0x9c9c], 0xa4: [at(2)]}, 2: {0: [at(3)]},
           3: {0: [SW], 0x100: [SW], 0x200: [SW]}}
STUBMEMCPY = {'memcpy_word_aligned': (0, 1, ('arg', 2))}
STUBWRITE = {'user_parameter_get_float': [(3, [0x40000000, 0x3f800000, 0x447a0000], 0)]}
STUBRET = {'animations_find': [0, 1, 5, 0xffffffff, 7], 'app_context_add_object': [0, at(3, 0x200)],
           'game_find_object': [0, 0x5555], 'float_divide': [0x3a83126f, 0]}
DATAPTR = {'DATA_AT_00126EA8': 0x00126EA8, 'DATA_AT_00126F1C': 0x00126F1C, 'DATA_AT_00126F5C': 0x00126F5C,
           'STRING_CHARACTER_SHADOW': 0x00126FA8}
RIRAND = 1
