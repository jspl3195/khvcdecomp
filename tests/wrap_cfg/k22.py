NOBJ = 9
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
FL = [0, 0x3f800000, 0xc0000000, 0x40a00000, 0x80000000, 0x41000000]
FUNCS = [('enemy_spawn', 0x0011dedc, [[at(0)]]),
         ('hitsphere_react', 0x0011ceac, [[at(3)]]),
         ('app_resume', 0x0011e154, [[at(4)]]),
         ('thunk_app_resume', 0x001093f4, [[at(4)]])]
VTABLES = {'help': {0x6c: 1, 0xb0: 0}, 'shell': {0x30: 3, 0x2c: 4}}
HELPER = 'help'
CHOICEN = {0: {0x40: [at(1)], 0x28: [at(2)], 0x278: [0, 1], 0x30: FL, 0x34: FL, 0x38: FL},
           1: {0x118: FL, 0x514: FL},
           3: {0x20: [at(4)], 4: [at(2)], 0x28: FL, 0x2c: FL, 0x34: FL, 0x38: FL, 0x50: [-1, 3], 0x54: [-1, 4], 0x58: [-1, 7, 8]},
           4: {0x94: [at(5)], 0xcc: [5, 0, 5], 0xa4: [0, at(6), at(6)], 0xd4: [0, at(7), at(7)], 0xb8: [0, 1], 0xa8: [at(1)],
               0xc: [at(8)]},
           8: {0: [(1, VTB + 0x400)]}}
RETSK = [(0, 0), at(0), (0, 7)]
RIRAND = 1
VRET = {('help', 0xb0): [123, 4567]}
STUBRET = {'random_floats': [at(1, 0x100)], 'float_to_int': [0, 1, 3, -5, -2, 4], 'vector_length': FL,
           'float_subtract': FL, 'float_multiply': [0x3f800000, 5], 'thunk_level_object_set_position': [0, 1, 9]}
