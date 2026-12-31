NOBJ = 5
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('enemy_setup_type', 0x001174ac, [[at(0)]])]
CHOICEN = {0: {0x104: [0, 1, 1, 2, 3, 4, 5, 5, 6, 7, 8, 8, 9, 9, 10, 11, 12, -1], 0x1c: [0, 1, 1, 2, 7],
               0x74: [at(1)]},
           1: {0x9c: [at(4)], 0xa4: [at(4, 0x100)]}}
STUBRET = {'game_find_object': [at(2), at(3), at(2), at(3, 0x40)], 'animations_find': [3, 5, -1, 0, 7, 2, 9]}
RIRAND = 1
