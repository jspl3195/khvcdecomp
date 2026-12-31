NOBJ = 9
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
FL = [0, 0x3f800000, 0xc0000000, 0x41200000, 0x80000000]
FUNCS = [('app_context_remove_object', 0x00121584, [[at(0)], [at(3), 0], [at(5)], [0, 1]]),
         ('collision_shape_update_bounds', 0x00121ab0, [[at(6)]]),
         ('animations_update', 0x00123c24, [[at(2)], [0, 1000], [16, 40], [0, 1, 1]])]
VTABLES = {'grp': {0xb8: 2}, 'help': {0xb0: 0}, 'obj': {4: 1, 8: 3, 0x24: 3}}
HELPER = 'help'
VTFIX = {0: 'obj'}
A = {4: [0, at(4), at(4)]}
for i in range(100):
    A[0x10 + 4 * i] = [-1, 3, 3]
    A[0x1a0 + 4 * i] = [100, 7, 1000]
    A[0x588 + 4 * i] = [0, 50, 999, -5]
    A[0x3f8 + 4 * i] = FL
for i in range(25):
    A[0x330 + 4 * i] = [0x01020304, 0x03030303, 0x02020101, 0]
CHOICEN = {0: {0xc: [at(1)]}, 1: {0x9c: [0, at(2)]}, 2: A, 5: {0: [(1, VTB)]},
           6: {8: FL, 0xc: FL, 0x10: FL, 0x34: [at(1)], 0x38: [at(7)], 0x3c: [0, 1, 2, 3], 0x44: [at(8)]},
           8: {0: [0, at(4)], 4: [0, at(4)], 8: [at(4), 0]}}
RETSK = [(0, 0), at(0), (0, 7)]
RIRAND = 1
VRET = {('obj', 8): [0, 0, 1], ('help', 0xb0): [123, 4567]}
VWRITE = {('obj', 8): (2, (0,), [at(4)])}
STUBRET = {'float_to_int': [10, -20, 300, 0, 7], 'float_multiply': [0x3f800000, 5]}
STUBWRITE = {'node_get_world_position': [(0, FL, 0), (0, [0x40000000, 0xc1000000, 0, 0x3f000000, 0x80000000], 4), (0, FL, 8)]}
