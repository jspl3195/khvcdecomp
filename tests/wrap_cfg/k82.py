NOBJ = 2
NATSZ = 0x400
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FUNCS = [('kh_GetFpStatusPtr', 0x0010CFA0, []), ('kh_GetErrnoPtr', 0x0010CF7C, [])]
VTABLES = {'help': {0xc0: 0}}
HELPER = 'help'
VRET = {('help', 0xc0): [at(0), at(1)]}
RIRAND = 1
