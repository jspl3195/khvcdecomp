NOBJ = 10
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
FUNCS = [('sound_set_create', 0x0010bec4, [[(0, 0), at(0, 0x200)], [at(5)], [0, 1, 2], [0, 1]]),
         ('app_context_play_music', 0x0011cfdc, [[at(8)], [at(6), at(6, 0x40)], [0, 1]])]
VTABLES = {'help': {0xc0: 0, 0xfc: 2, 0x14: 1, 0x68: 1, 0xc8: 3, 0xc: 2, 8: 2, 0x6c: 1}, 'media': {0x10: 4}, 'shell': {8: 3}}
HELPER = 'help'
CHOICEN = {3: {0: [(1, VTB + 2 * 0x400)]}, 4: {0: [(1, VTB + 1 * 0x400)]},
           5: {0: [at(6)], 4: [at(6, 0x40)], 8: [at(6, 0x80)]},
           2: {0xc: [at(3)], 0xa8: [at(9)]}, 9: {0x598: [0, 40, 100]},
           8: {8: [0, at(1)], 0xc: [at(2)]}}
RETSK = [(0, 0), at(0), (0, 7)]
RIRAND = 1
VRET = {('help', 0xc0): [at(2)], ('help', 0xfc): [0, 1, 0, 0, 1, 0, 0], ('help', 0x14): [7, 10, 4],
        ('help', 0x68): [at(7, 0x40 * k) for k in range(31)], ('shell', 8): [0, 0, 0, 0, 5],
        ('media', 0x10): [0, 0, 0, 3]}
VWRITE = {('shell', 8): (2, (0,), [at(4)])}
STUBRET = {'helper_malloc_2': [0, at(1, 0x200)], 'sound_set_load_file': [-1, 0, 100], 'sound_set_create': [at(1), 0],
           'sound_set_play': [0, 7], 'sound_set_loop': [0, 1]}
VDUMP = {('media', 0x10): {2: 3}}
DATAPTR = {'STRING_MP3': 0x00127EB0, 'STRING_MID': 0x00127EB4, 'STRING_QCP': 0x00127EB8, 'STRING_PMD': 0x00127EBC}
