NOBJ = 6
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
FUNCS = [('boss_combat_region_setup', 0x0011868C, [[at(0)], [at(5)]])]
VTABLES = {'help': {0x6c: 1, 0x68: 1}}
HELPER = 'help'
VRET = {('help', 0x68): [at(4, 0x400), 0x6868]}
CHOICEN = {0: {0x84: [at(1)], 8: [0x0808], 0x12c: [0, 2, 0x11223344], 0x128: [0x11223344]},
           1: {0x94: [0x9494], 0xa4: [0x0a4a4]}}
STUBWRITE = {'user_parameter_get_text_2': [(3, [0, at(3), None, at(3, 0x10)], 0)],
             'user_parameter_get_float': [(3, [0x3f800000, None], 0)]}
STUBRET = {'string_split': [0, 2, 3, 0xffffffff, 1], 'helper_malloc': [at(4), at(4, 0x40), at(4, 0x80)],
           'game_find_object': [0, 0x5555, 0x7777], 'string_hash': [0x1234, 0x9876],
           'hitsphere_create': [0x4141, 0], 'item_drops_create': [0x1d1d]}
DATAPTR = {'STRING_CARRIAGE_RETURN_NEWLINE_00126E2C': 0x00126E2C}
RIRAND = 1
