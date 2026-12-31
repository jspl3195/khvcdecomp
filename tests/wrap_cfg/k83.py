NOBJ = 11
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
SCR = 0x400 + NOBJ * NATSZ + 0xc00
def vt(j): return (1, SCR + 0x1000 + 0x400 * j)
FUNCS = [('kh_OnKey', 0x0011A804, [[at(0)], [0x100, 0x101], [0xe030, 0xe030, 0xe030, 0xe035, 0xe022, 0xe037],
                                   [0, 7, 0x10000]])]
CHOICEN = {0: {0xc: [at(1)], 0x90: [0, 0, 0, 0, 0, 1], 0xa0: [0, at(5)], 0xa4: [0, at(6), at(6)], 0xa8: [at(2)],
               0xcc: [0, 5, 5, 3], 0xd0: [at(7)], 0xd4: [at(3)]},
           1: {0: [vt(0)]},
           2: {0x514: [0, 0x3f800000, 0x3f800000, 0xbf800000], 0x5dc: [0xe035, 0xe022, 0xe030, 0xe037],
               0x5ec: [0xe037, 0x1e036, 0xe036]},
           3: {0x58: [0, 0, 1], 0x5c: [0, 0, 1], 0x3c: [4], 0x34: [at(8)]},
           4: {0x3c: [0, 0, 0, 1, 4], 0x34: [at(8)]},
           6: {0x20c: [0, 0, 1]},
           8: {4: [at(9), at(9), 0]}, 9: {0x30: [at(10)]}, 10: {0x38: [0x3838]}}
VTABLES = {'a_shell': {0x18: 2}, 'help': {0x2c: 2, 0x6c: 1}}
HELPER = 'help'
VRET = {('help', 0x2c): [1, 1, 0, 1, 0, 1, 1, 1]}
STUBRET = {'screen_stack_top': [0, at(3), at(4), at(4), at(3)], 'screen_stack_get_text': [0x7700, 0x7800],
           'ui_element_find_child': [0, 0, 5], 'screen_stack_handle_key': [0, 0, 1]}
STUBWRITE = {'memcpy_word_aligned': [(0, [0x251509C8], 0), (0, [0x19408333], 4), (0, [0x10FB280A], 8),
                                     (0, [0x14741FD6], 0xc), (0, [0x0252B33F], 0x10)]}
DATAPTR = {'DATA_AT_001279E0': 0x001279E0}
RIRAND = 1
