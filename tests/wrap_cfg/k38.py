NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('enemy_end_attack', 0x0010eb74, [[at(0)], [0, 100, 499, 500, 501, 1000]])]
CHOICEN = {0: {0x104: [0, 1, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, -1], 0x138: [0x65, 0x66, 0x66, 0x67],
               0x20: [5, 7], 0x28: [5, 6, 7], 0x160: [0, 500, 1000], 0x68: [0, 1, 0, 2], 0x74: [at(1)]}}
STUBRET = {'animations_get_state': [4, 3, 0, 4, 0xff]}
RIRAND = 1
