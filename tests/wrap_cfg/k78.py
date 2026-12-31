NOBJ = 4
NATSZ = 0x400
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FUNCS = [('kh_HandleEvent', 0x0010E060,
          [[at(0)], [0, 1, 2, 3, 4, 7, 8, 9, 0x100, 0x101, 0x102, 0x405, 0x500, 0x7000, 0x500, 0x102, 8],
           [0, 1, 0x35], [5, 0x1234]])]
CHOICEN = {0: {0xc: [at(1)], 0x94: [at(2)], 0x64: [0x6464], 0x90: [0, 1, 0], 0xa4: [0, at(3)], 0xa8: [0, at(3)]},
           2: {0: [3, 7]}}
VTABLES = {'shell': {0x18: 2}, 'help': {0xac: 0, 0x8c: 3}}
VTFIX = {0: 'shell'}
HELPER = 'help'
VRET = {('help', 0x8c): [0x02000000, 0x03000000, 0x04010000, 0xff000000], ('help', 0xac): [12345]}
RIRAND = 1
STUBWRITE = {'app_context_stop_music': [(0, [0], 0)]}
