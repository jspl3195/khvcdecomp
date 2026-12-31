NOBJ = 11
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
SCR = 0x400 + NOBJ * NATSZ + 0xc00
def vt(j): return (1, SCR + 0x1000 + 0x400 * j)
FUNCS = [('app_tick', 0x001242B4, [[at(0)]])]
CHOICEN = {0: {0xc: [at(1)], 0x14: [at(2)], 0x68: [at(3)], 0x6c: [0x6c6c], 0x70: [at(4)], 0x9c: [0x9c9c],
               0xa4: [0, at(9)], 0xa0: [0, at(9)], 0x90: [0, 0, 0, 5, 0xfffffffd], 0xa8: [at(8)],
               0xcc: list(range(0x12)) + [0, 0, 1, 4, 0xe, 0xf, 0x10, 0xe, 0xf, 0x10, 0xffffffff], 0xd0: [at(0)], 0xd4: [at(7)],
               0x94: [0x9494], 0xac: [0, 900, 1200, 750, 760, 1050, 800], 0x8c: [10, 30, 50]},
           1: {0: [vt(0)]}, 2: {0: [vt(1)]}, 3: {0: [vt(2)]}, 4: {0: [vt(3)]},
           5: {8: [at(6)], 0x38: [0, 1, 0x100, 0], 0x3c: [4, 0, 2, 4]}, 6: {4: [0x00500040, 0xffb0ff81]},
           7: {0xc0: [0, 1]}, 8: {0x71c: [0, 1]}}
VTABLES = {'a_shell': {0x18: 2, 0x2c: 4}, 'b_disp': {0x1c: 2, 0x24: 2}, 'c_tg': {0x44: 2}, 'd_dib': {0x24: 4},
           'help': {0xb0: 0}}
HELPER = 'help'
VRET = {('help', 0xb0): [1000, 1010, 1300, 1050, 2100]}
STUBRET = {'screen_stack_top': [0, at(5), at(5)], 'intro_create': [at(9), at(9), 0], 'progress_save': [0, 1],
           'text_line_create': [at(10)]}
STUBWRITE = {'intro_create': [(2, [0, 0, 3], 0)], 'app_update': [(0, [0, 0, 5], 0xcc)],
             'app_load_level': [(0, [0, 3, 2], 0xcc)], 'screen_stack_top': [(0, [None, 0xe, 0xf, 0x10, 5, None], 0xcc)]}
DATAPTR = {'STRING_SAVEGAME_DOT_DAT': 0x00127A48, 'app_tick': 0x001242B4}
RIRAND = 1
