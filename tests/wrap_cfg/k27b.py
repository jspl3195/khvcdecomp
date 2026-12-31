NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('app_context_set_music', 0x0012031c, [[at(0)], [0, 1, 2, 3, 0, 1]])]
VTABLES = {'help': {0x10: 2, 0x20: 4}}
HELPER = 'help'
VRET = {('help', 0x10): [0, 1, 0, -1, 0]}
CHOICEN = {0: {0: [0, 1, 2, 3, 0], 4: [0, at(3), 0], 0xc: [at(1)]}, 1: {0xc4: [at(2, 0x40)], 0xa8: [at(2)]}}
STUBRET = {'sound_set_create': [at(3, 0x100), 0, at(3, 0x200)], 'helper_malloc': [at(3, 0x300), at(3, 0x400)]}
DATAPTR = {'STRING_TRAINING_DOT_MID': 0x00127F7C, 'STRING_TRAINING_00127F8C': 0x00127F8C,
           'STRING_PERCENT_S_PERCENT_S': 0x00127F98, 'STRING_DOT_MID': 0x00127FA0, 'STRING_DEATH_DOT_MID': 0x00127FA8}
RIRAND = 1
