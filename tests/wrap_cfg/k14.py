NOBJ = 8
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
O = [(0, 0), at(0, 0x200)]
FUNCS = [('combat_region_create', 0x0010b478, [O, [at(4), 0], [at(7), 0]]),
         ('motion_entity_create', 0x0010b5e8, [O, [at(4), 0], [at(7), 0]]),
         ('boss_combat_region_create', 0x0010b870, [O, [at(4), 0], [at(7), 0]]),
         ('text_table_create', 0x0010be14, [O])]
VTABLES = {'obj': {0: 1}, 'help': {0xc0: 0}}
HELPER = 'help'
VTFIX = {0: 'obj'}
CHOICEN = {6: {0x94: [0, at(5), at(3)]}, 0: {0x200: [0, 5, 0x12345678]}, 1: {0x200: [0, 5, 0x12345678]}}
RETSK = [(0, 0), at(0), at(1), (0, 7)]
RIRAND = 1
VRET = {("help", 0xc0): [at(6)]}
STUBRET = {"helper_malloc_2": [0, at(1, 0x200)], "m3g_load_last_object": [0, at(2), at(3)]}
DATAPTR = {'STRING_LANGUAGE_DOT_M3G': 0x001279D0}
