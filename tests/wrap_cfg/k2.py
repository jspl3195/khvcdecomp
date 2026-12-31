NOBJ = 16
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
SCR = 0x400 + 16 * 0x400 + 0xc00
P = [1, 3, 5, 7, 9, 11, 13]
FUNCS = [('app_restart_timer', 0x0010a080, [[at(0)]]), ('key_picker_unbind_duplicates', 0x0010a498, [[at(0)], [0, 1, 2, 3, 4, 5, 6]])]
VTABLES = {'shell': {0x2c: 4, 0x30: 3}, 'ui': {8: 4}}
VTREL = ['ui']
VTFIX = {0: ['shell', 'ui']}
CHOICEN = {0: {0xc: [at(14)]}}
for i, k in enumerate(P):
    CHOICEN[0][0x44 + 4 * i] = [at(k)]
    CHOICEN[k] = {0x40: [at(2), at(4), at(6)], 0x44: [(1, SCR + 0x800 + 0x40 * i)]}
for k in (2, 4, 6):
    CHOICEN[k] = {0xc: [1, 2, 3]}
VWRITE = {('ui', 8): (0, (0x44, 0), [0x1234, 0xe010, 0xe010, 0x55])}
RETSK = [(0, 0), (0, 1), (0, 0xffffffff)]
