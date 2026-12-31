NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('level_object_unload_clipart', 0x0012164c, [[at(0)], [0, 1], [0, 1]])]
VTABLES = {'help': {0x6c: 1}}
HELPER = 'help'
CHOICEN = {0: {0x18: [0, at(1)], 0x14: [0, at(2)], 0x84: [at(3)], 8: [at(2, 0x100)]},
           3: {0x94: [at(1, 0x200)], 0xa4: [at(2, 0x300)]}}
RIRAND = 1
