NOBJ = 3
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('hud_resume', 0x001051d4, [[at(0)]])]
CHOICEN = {0: {0xd0: [0, 0, 1, 0x100], 0x44: [at(1)]}, 1: {0xcc: [5, 5, 0, 4, 0x105], 0x94: [at(2)]}}
RAWOFF = [0xd0]
RIRAND = 1
