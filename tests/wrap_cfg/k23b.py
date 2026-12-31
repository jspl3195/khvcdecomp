NOBJ = 8
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('app_context_add_object', 0x0011ae04, [[at(0)], [at(2, 0x100)], [at(3)], [0, 1], [0, 1]]),
         ('thunk_animations_add_from_scene', 0x0010e948, [[at(7)], [0, at(3)]])]
VTABLES = {'help': {0x14: 1, 0x68: 1, 8: 2, 0xc: 2, 0x6c: 1, 0xb0: 0},
           'sw': {4: 1, 8: 3, 0x28: 3, 0x44: 2, 0xb4: 2}}
HELPER = 'help'
VTFIX = {3: 'sw', 4: 'sw', 5: 'sw', 6: 'sw'}
CHOICEN = {0: {0xc: [at(1)]}, 1: {0x94: [at(2)], 0x6c: [0, at(3), at(3)], 0x9c: [at(7)]}}
VRET = {('help', 0xb0): [123, 4567], ('help', 0x68): [at(2, 0x200), at(2, 0x300)], ('help', 0x14): [3, 7, 11],
        ('sw', 8): [0, 1, 0, 0]}
VWRITE = {('sw', 0x28): (2, (0,), [0, at(4), at(4)]), ('sw', 0x44): (1, (0,), [0, at(5), at(5)]),
          ('sw', 8): (2, (0,), [at(6), at(4), at(6), at(5), at(4)])}
STUBRET = {'m3g_load_last_object': [0, at(5), at(5)], 'string_hash': [0x1234, 0x5678]}
RIRAND = 1
DATAPTR = {'STRING_TRANSFORM': 0x00127EF4, 'STRING_DOT_M3G_00127F00': 0x00127F00}
