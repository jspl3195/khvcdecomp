NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
F = [0, 0x80000000, 0x3f800000, 0xbf800000, 0x40a00000, 0xc0a00000, 0x41200000, 0xc1200000, 0x7fc00000]
FUNCS = [('progress_add_health', 0x0010d074, [[at(0)], F])]
CHOICEN = {0: {0x514: F, 0x518: F, 0x5ac: [0, 1, 2, -1], 0x5b0: [0, 1, -1, 0, 0], 0x724: [at(1)]},
           1: {0xa8: [at(0), at(2)], 0xa4: [at(3)], 0xd4: [at(3, 0x400)]},
           2: {0x518: F}, 3: {0x1f8: [at(3, 0x100)]}}
STUBRET = {'float_add': F, 'float_multiply': F}
RIRAND = 1
