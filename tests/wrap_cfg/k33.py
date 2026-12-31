NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('character_die', 0x0010f1fc, [[at(0)]])]
CHOICEN = {0: {0x84: [at(1)]}, 1: {0xa4: [at(2)], 0x94: [at(3)]}, 2: {8: [at(3, 0x100), 0]}}
STUBRET = {'game_find_object': [at(2), at(2, 0)]}
RIRAND = 1
