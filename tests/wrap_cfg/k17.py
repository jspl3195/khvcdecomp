NOBJ = 9
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('app_context_run_object_script', 0x0011d040, [[at(0)], [0x21bf9442, 5], [0x3c5a569e, 7]]),
         ('records_load', 0x0011b5f0, [[at(8)]]),
         ('settings_load', 0x0011b6f0, [[at(8)], [at(6, 0x100)]]),
         ('animations_reset', 0x0011e0fc, [[at(2)]])]
VTABLES = {'obj': {4: 1}, 'help': {0x68: 1, 0x6c: 1}}
HELPER = 'help'
VTFIX = {0: 'obj'}
CHOICEN = {0: {0xc: [at(1)]}, 1: {0xa4: [at(2)], 0x94: [at(3)], 0xb4: [0, 1, 2]}, 4: {8: [at(5)]},
           7: {0: [0, at(6)], 4: [0, at(5)], 8: [at(6), 0]},
           2: {4: [0, at(5)], 0xc: [5]},
           8: dict([(0x5f0 + 4 * i, [0, at(6)]) for i in range(25)] + [(0x724, [at(1)]), (0x590, [0, at(6)])])}
RETSK = [(0, 0), at(0), (0, 7)]
RIRAND = 1
VRET = {('help', 0x68): [at(6), 0, at(6, 0x40)]}
STUBRET = {'game_find_object': [0, at(4), at(4)], 'script_parse_lines': [0, 1, 2, 3], 'progress_read_file': [0, 1, 5],
           'save_read_int': [3, 9, 0x40, -1, 77], 'save_read_string': [at(6), 0, at(5)]}
STUBWRITE = {'user_parameter_get_text_2': [(3, [0, at(6), at(6)], 0)], 'script_parse_lines': [(2, [at(7)], 0)]}
DATAPTR = {'STRING_SCOREDATA_DOT_DAT': 0x001278C8}
