NOBJ = 8
NATSZ = 0x400
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
def vt(j): return (1, 0x4000 + 0x400 * j)
FUNCS = [('kh_OnAppStart', 0x00119678, [[at(0)]])]
D = [0, 0x3f800000, 0x41f00000]
OK = [at(7)] * 6 + [0]
CHOICEN = {0: {0xc: [at(1)], 0x14: [at(2)], 0x24: [0x00a000b0, 0x01000080]},
           1: {0: [vt(0)]}, 2: {0: [vt(1)]}, 3: {0: [vt(2)]}, 4: {0: [vt(3)]}, 5: {0: [vt(4)]},
           6: {8: [0x1234], 0x14: [0x00b000a0], 0x18: [0x160]}}
VTABLES = {'a_shell': {8: 3, 0x10: 2}, 'b_disp': {0x40: 2, 0x44: 3}, 'c_sw': {0x10: 3}, 'd_tg': {0x20: 9},
           'e_bmp': {4: 1, 8: 3}, 'help': {0x6c: 1}}
HELPER = 'help'
VRET = {('a_shell', 8): [0, 0, 0, 0, 0, 1], ('c_sw', 0x10): [0, 0, 0, 0, 3], ('b_disp', 0x40): [0, 0, 0, 1],
        ('e_bmp', 8): [0, 0, 0, 2], ('d_tg', 0x20): [0, 0, 0, 4]}
VWRITE = {('a_shell', 8): [(2, (0,), [at(3)])], ('c_sw', 0x10): [(2, (0,), [at(4)])],
          ('b_disp', 0x40): [(1, (0,), [at(5)])], ('e_bmp', 8): [(2, (0,), [at(6)])]}
STUBRET = {n: OK for n in ('animations_create', 'app_context_create', 'intro_create', 'text_table_create',
                           'progress_create', 'screen_stack_create')}
STUBRET.update({'string_to_float': D, 'float_to_int': [7, 30]})
STUBWRITE = {'text_table_get_text': [(2, [0, at(7, 0x40)], 0)],
             'app_context_create': [(1, [at(7), 0, 0], -0x24), (1, [0, 0, 0, 0, 5], 0)],
             'intro_create': [(2, [0, 0, 0, 0, 0, 6], 0)],
             'kh_show_error': [(0, [0, 0, 3], 0x90)]}
RIRAND = 1
