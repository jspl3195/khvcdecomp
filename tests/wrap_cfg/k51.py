NOBJ = 6
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('enemy_dying_step', 0x0010f058, [[at(0)], [0, 100, 499, 500, 501, 1000]])]
CHOICEN = {0: {0x104: [1, 1, 1, 2, 5], 0x14c: [0x65, 0x65, 0x66, 0x66, 0x67], 0x174: [0, 500, 1000],
               0x20: [5, 7], 0x28: [5, 6], 0x74: [at(1)], 0x40: [at(2)], 0x70: [at(3)], 0x134: [at(4)]},
           1: {0xa8: [at(5)], 0xbc: [0, at(5, 0x400)]}, 5: {0x594: [0, 1, -1, 5]}}
STUBRET = {'enemy_end_attack': [0, 1, 7]}
STUBWRITE = {'level_object_get_position': [(0, [0x3f800000, 0x40400000], 0), (0, [0x41000000, 0], 4), (0, [7, 8], 8)]}
RIRAND = 1
