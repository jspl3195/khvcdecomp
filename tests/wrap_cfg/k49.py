NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
FUNCS = [('intro_create', 0x0010bb2c, [[0, at(0)], [0, 1, 7], [at(3)]]),
         ('motion_entity_destroy', 0x0010c8b8, [[at(1)], [0, 1]])]
VTABLES = {'help': {0xc0: 0, 0x6c: 1}, 'sw': {4: 1}}
HELPER = 'help'
VRET = {('help', 0xc0): [at(2)]}
CHOICEN = {0: {0x9c: [0x12345678], 0xa0: [0x12345678], 0: [0x12345678]},
           1: {0x110: [0, at(1, 0x400)], 0x114: [0, at(1, 0x500)], 0x158: [0, at(2, 0x400)]},
           2: {0x400: [(1, VTB + 0x400)]}}
STUBRET = {'helper_malloc_2': [at(0), 0]}
RIRAND = 1
