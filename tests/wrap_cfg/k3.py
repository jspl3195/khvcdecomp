NOBJ = 8
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
O = [(0, 0), at(0, 0x200)]
FUNCS = [('animations_create', 0x0010b804, [O]),
         ('level_object_create', 0x0010b8cc, [O, [at(4), at(5)], [at(7)]]),
         ('collision_shape_create', 0x0010b9b4, [O]),
         ('app_context_create', 0x0010c218, [O, [at(7, 0x100)]]),
         ('collision_shape_destroy', 0x0010cc9c, [[at(0)], [0, 1]]),
         ('text_table_destroy', 0x0010cda4, [[at(0)], [0, 1]]),
         ('app_context_destroy', 0x0010cee4, [[at(0)], [0, 1]])]
VTABLES = {'obj': {0: 1, 4: 1, 0x10: 3}, 'help': {0xc0: 0, 0x6c: 1}}
HELPER = 'help'
VTFIX = {0: 'obj'}
CHOICEN = {0: {0x4: [0, at(4)], 0x8: [0, at(5)], 0x10: [0, at(4)], 0x38: [0, at(7)], 0x3c: [0, 1, 3, 8],
               0x44: [0, at(3, 4)]},
           3: {4 * i: [0, at(4), at(5)] for i in range(1, 9)},
           6: {0x64: [at(4), at(5)]}}
RETSK = [(0, 0), at(0), at(1), (0, 7)]
VRET = {("help", 0xc0): [at(6)]}
STUBRET = {"helper_malloc_2": [(0, 0), at(1, 0x200)], "helper_malloc": [at(5, 0x200)]}
CHOICEN[0][0x200] = [0, 5, 0x12345678]
CHOICEN[1] = {0x200: [0, 5, 0x12345678]}
